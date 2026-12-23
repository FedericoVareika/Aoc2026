#include "aoc.h"
#include "aoc.c"

#include <stdio.h>

int main(int argc, char *argv[]) {
    printf("argc: %d\n", argc);
    Arena *arena = arena_alloc();
    // TODO(fede): Return something for errors, this doesnt handle them at all lol
    Args args = aoc_parse_args(arena, argc, argv);

    aoc_main(arena, args);

    return 0;
}
