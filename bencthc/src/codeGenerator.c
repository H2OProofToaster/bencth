//
// Created by nick on 7/19/26.
//

#include "codeGenerator.h"

#include "parser.h"
#include "file.h"
#include "string.h"
#include "allocator.h"
#include "exit.h"
#include "symbols.h"

static Arena* codegenArena = NULL;
static int fd = -1;
static int stackOffset = 0;
static Context* context;

void writeInstruction(const char* mnem, const int count, const char** ops) {

  //  mnem  ops
  //^^
  b_fwrite(fd, "\t", 1);

  //  mnem  ops
  //  ^^^^
  b_fwrite(fd, mnem, b_strlen(mnem));

  for (int i = 0; i < count; i++) {

    //write space after first op
    if (i == 0) {

      //  mnem  ops
      //      ^^
      b_fwrite(fd, " ", 1);
    }

    //write comma space after other ops
    else {

      //  mnem  op1, op2
      //           ^^
      b_fwrite(fd, ", ", 2);
    }

    //  mnem  ops
    //        ^^^
    b_fwrite(fd, ops[i], b_strlen(ops[i]));
  }

  //  mnem  ops
  //           ^
  b_fwrite(fd, "\n", 1);
}

void writeLabel(const char* label) {

  //label:
  //^^^^^
  b_fwrite(fd, label, b_strlen(label));

  //label:
  //     ^^
  b_fwrite(fd, ":\n", 2);
}

void writeDirective(const char* directive, const char* args) {

  //  .directive  args
  //^^^
  b_fwrite(fd, "\t.", 2);

  //  .directive  args
  //   ^^^^^^^^^
  b_fwrite(fd, directive, b_strlen(directive));

  //  .directive  args
  //            ^^
  b_fwrite(fd, "\t", 1);

  //  .directive  args
  //              ^^^^
  b_fwrite(fd, args, b_strlen(args));

  //  .directive  args
  //                  ^
  b_fwrite(fd, "\n", 1);
}

void writeComment(const char* comment) {

  //#comment
  //^
  b_fwrite(fd, "#", 1);

  //#comment
  // ^^^^^^^
  b_fwrite(fd, comment, b_strlen(comment));

  //#comment
  //        ^
  b_fwrite(fd, "\n", 1);
}

int reserve(const int size) {

  stackOffset += size;
  writeInstruction("subq", 2, (const char*[]) { b_concat(codegenArena, "$", b_intToString(codegenArena, size)), "%rsp" });
  return stackOffset;
}

const char* getStackOffset(const Symbol* s) {
  
  return b_concatArray(codegenArena, 3, (const char*[]) { "-", b_intToString(codegenArena, s->offset), "(%rbp)" } );
}

const char* generateExpression(const Expression* expression) {

  switch (expression->type) {

    case EXPRESSION_CONSTANT:
      return b_concat(codegenArena, "$", b_intToString(codegenArena, expression->constant.constant));
    
    case EXPRESSION_IDENTIFIER:
      return getStackOffset(getSymbol(context->symbolTable, expression->identifier.identifier));

    case EXPRESSION_BINARY:

      if (expression->binary.operator == EQUALS) {

        //left is guaranteed to be an identifier from parsing
        writeInstruction("movq", 2, (const char*[]) { generateExpression(expression->binary.right),
                                                                  getStackOffset(getSymbol(context->symbolTable, expression->binary.left->identifier.identifier)) } );

        return NULL;
      }

      //load arguments into rax and rdx
      //move first argument into rax
      //movq <left>, %rax
      writeInstruction("movq", 2, (const char*[]) { generateExpression(expression->binary.left), "%rax"} );

      //move second argument into rbx
      //movq <right>, %rbx
      writeInstruction("movq", 2, (const char*[]) { generateExpression(expression->binary.right), "%rbx"} );

      switch (expression->binary.operator) {

        case PLUS:
          writeInstruction("addq", 2, (const char*[]) { "%rbx", "%rax"} );
          break;

        case MINUS:
          writeInstruction("subq", 2, (const char*[]) { "%rbx", "%rax"} );
          break;

        case STAR:
          writeInstruction("imul", 2, (const char*[]) { "%rbx", "%rax"} );
          break;

        case FORWARD_SLASH: //clean division only; remainder gets thrown away
          writeInstruction("cqo", 0, NULL); //sign extend rdx from rax
          writeInstruction("idiv", 1, (const char*[]) { "%rbx" } );
          break;

        default:
          die("unexpected operator");
      }
  }

  return "%rax";
}

/* # Generate Initializer 
 * Returns the address of the final calculated value of an initializer,
 * or if it can be calculated at compile time, that number directly
*/
const char* generateInitializer(const Initializer* initializer, const TokenType type) {

  switch (type) {

    case INT:
      return generateExpression(initializer->assignmentExpression);

    default:
      die("unexpected type specifier");
  }
}

void generateDeclaration(const Declaration* declaration) {

  //reserve space for declared type
  switch (declaration->typeSpecifier->type) {

    case INT:
      //reserve 4 bytes for int
      declaration->symbol->size = 4;
      declaration->symbol->offset = reserve(declaration->symbol->size);
      break;

    default :
      die("unexpected type specifier");
  }

  //store initialized value if one
  if (declaration->initializer) {

    writeInstruction("movq", 2, (const char*[]) { generateInitializer(declaration->initializer, declaration->typeSpecifier->type),
                                                              getStackOffset(declaration->symbol) } );
  }
}

void generateStatement(const Statement* statement) {

  switch (statement->type) {

    case STATEMENT_EXPRESSION:
      generateExpression(statement->expression.expression);
      return;

    case STATEMENT_JUMP:
      //return is the only jump keyword right now
      //move return value into rax
      //mov <expression>, %rax
      writeInstruction("movq", 2, (const char*[]) { generateExpression(statement->expression.expression), "%rax" } );
      return;
  }
}

void generateFunction(const Function* function) {

  writeLabel(function->identifier->literal.b_string);

  //prologue
  writeInstruction("pushq", 1, (const char*[]) { "%rbp" });
  writeInstruction("movq", 2, (const char*[]) { "%rsp", "rbp" });

  for (Declaration* declaration = function->declarations; declaration != NULL; declaration = declaration->next) {

    generateDeclaration(declaration);
  }

  for (Statement* statement = function->statements; statement != NULL; statement = statement->next) {

    generateStatement(statement);
  }

  //epilogue
  writeInstruction("movq", 2, (const char*[]) { "%rbp", "%rsp" });
  writeInstruction("popq", 1, (const char*[]) { "%rbp" });
  writeInstruction("ret", 0, NULL);
}

Arena* generate(const Source* s, const char* name) {

  codegenArena = b_allocArena();
  context = s->context;

  if (name != NULL) { fd = b_fopenWrite(b_concat(codegenArena, name, ".s")); }
  else { fd = b_fopenWrite("a.s"); }

  writeDirective("globl", "main");
  generateFunction(s->main);

  return codegenArena;
}