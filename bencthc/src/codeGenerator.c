//
// Created by nick on 7/19/26.
//

#include "codeGenerator.h"

#include "parser.h"
#include "utils/file.h"
#include "utils/string.h"
#include "utils/allocator.h"
#include "utils/exit.h"
#include "symbols.h"

static Arena* codegenArena = NULL;
static int fd = -1;
static int stackOffset = 0;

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

    writeInstruction("movq", 2, (const char*[]) { generateInitializer(declaration->initializer),
                                                              b_concat (
                                                                codegenArena,
                                                                "-",
                                                                b_concat (
                                                                    codegenArena,
                                                                    b_intToString(codegenArena, declaration->symbol->offset),
                                                                    "(%rbp)"
                                                                  )
                                                                )
                                                              });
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

int generate(const Source* s, const char* name) {

  codegenArena = b_allocArena();

  if (name != NULL) { fd = b_fopenWrite(b_concat(codegenArena, name, ".s")); }
  else { fd = b_fopenWrite("a.s"); }

  writeDirective("globl", "main");
  generateFunction(s->main);

  return fd;
}