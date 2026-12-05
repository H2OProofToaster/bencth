add_library(bencthc_headers STATIC)

target_sources(bencthc_headers
    PUBLIC
        FILE_SET HEADERS
        BASE_DIRS include
        FILES 
            include/lexer.h
            include/parser.h
            include/codeGenerator.h
            include/symbols.h
)

add_executable(bencthc 
    src/main.c
    src/lexer.c
    src/parser.c
    src/codeGenerator.c
    src/symbols.c
)

target_link_libraries(bencthc PRIVATE bencthc_headers)