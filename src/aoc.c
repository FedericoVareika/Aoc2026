#include "base/base_inc.c"
#include "thread_context/thread_context_inc.c"

#include "day1.c"
#include "day2.c"

internal Args aoc_parse_args(Arena *arena, int argc, char *argv[]) {
    Args result = {0};
    for (int i = 1; i < argc; i++) {
        String8 arg_string = str8_from_cstr(argv[i]);

        if (0) {
        } else if (str8_eq(arg_string, S8("-day"))) {
            bool parse_result = true;
            String8 val_string;
            if (i + 1 >= argc || argv[i + 1][0] == '-') {
                parse_result = false;
                val_string = S8("[Nothing]");
            } else {
                val_string = str8_from_cstr(argv[++i]);
                parse_result = u32_from_str8(val_string, &result.day);
            }

            if (!parse_result) {
                printf("Expected u32 for flag value %.*s, got %.*s\n",
                        (int)arg_string.size, arg_string.str,
                        (int)val_string.size, val_string.str);
            }

        } else if (str8_eq(arg_string, S8("-in"))) {
            bool parse_result = true;
            String8 val_string;
            if (i + 1 >= argc || argv[i + 1][0] == '-') {
                parse_result = false;
                val_string = S8("[Nothing]");
            } else {
                val_string = str8_from_cstr(argv[++i]);
                result.filename_in = str8_copy(arena, val_string);
            }

            if (!parse_result) {
                printf("Expected string for flag value %.*s, got %.*s\n",
                        (int)arg_string.size, arg_string.str,
                        (int)val_string.size, val_string.str);
            }
        // } else if (str8_eq(arg_string, S8("-out"))) {
        //     bool parse_result = true;
        //     String8 val_string;
        //     if (i + 1 >= argc || argv[i + 1][0] == '-') {
        //         parse_result = false;
        //         val_string = S8("[Nothing]");
        //     } else {
        //         val_string = str8_from_cstr(argv[++i]);
        //         result.filename_out = str8_copy(arena, val_string);
        //     }
        //
        //     if (!parse_result) {
        //         printf("Expected string for flag value %.*s, got %.*s\n",
        //                 (int)arg_string.size, arg_string.str,
        //                 (int)val_string.size, val_string.str);
        //     }
        } else {
            printf("Unrecognized argument: %.*s\n",
                    (int)arg_string.size, arg_string.str);
        }
    }

    return result;
}

void aoc_main(Arena *arena, Args args) {
    char *filename_in_cstr = cstr_from_str8(arena, args.filename_in);

    Arena *file_arena = arena_alloc();
    String8 in = read_entire_file(file_arena, filename_in_cstr);

    switch(args.day) {
    case 1: 
        day1(in);
        break;
    case 2: 
        day2(in);
        break;
    }
}
