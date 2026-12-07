enable_language(ASM)

add_library(bencth STATIC
    src/allocator.c
    src/exit.c
    src/file.c
    src/memory.c
    src/print.c
    src/string.c

    src/syscalls/close.s
    src/syscalls/exit.s
    src/syscalls/fstat.s
    src/syscalls/lseek.s
    src/syscalls/mmap.s
    src/syscalls/munmap.s
    src/syscalls/open.s
    src/syscalls/read.s
    src/syscalls/write.s
)

add_library(bencth::bencth ALIAS bencth)

target_include_directories(bencth PUBLIC include)

# -ffreestanding assumes no standard library
# -nostdinc doesn't search system directories for headers
# -fno-stack-protector removes buffer guards
# -fno-tree-loop-distribute-patterns doesn't auto-replace loops with libc functions
target_compile_options(bencth PUBLIC
        -ffreestanding
        -nostdinc
        -fno-stack-protector
        -fno-tree-loop-distribute-patterns
)

# -nostdlib doesn't implicitly link against libc
# -static prevents dynamic linking
target_link_options(bencth PUBLIC
        -nostdlib
        -static
)

target_link_libraries(bencth PRIVATE bencth_options)

add_library(bencth_start OBJECT ${PROJECT_SOURCE_DIR}/runtime/b_crt.s)