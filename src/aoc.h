#ifndef AOC_H
#define AOC_H

#include "base/base_inc.h"
#include "thread_context/thread_context_inc.h"

typedef struct Args Args;
struct Args {
    u32 day;
    String8 filename_in;
    String8 filename_out;
};

internal Args aoc_parse_args(Arena *arena, int argc, char *argv[]);

internal void aoc_main(Arena *arena, Args args);

#endif // AOC_H
