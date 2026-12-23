
u8 positions[256] = {
    ['r'] = 0,
    ['o'] = 1,
    ['y'] = 2,
    ['g'] = 3,
    ['b'] = 4,
    ['v'] = 5,
};

void day2(String8 in) {

    // For part 2
    u32 instructions[6] = {0};
    u32 total_instructions = 0;

    u32 travel = 0;
    u8 current_color = 'r';    

    for (u32 i = 0; i < in.size; i++) {
        if (in.str[i] > 'z' || in.str[i] < 'a') {
            break;
        }

        u8 next_color = in.str[i];
        u8 current_pos = positions[current_color];
        if (positions[next_color] <= current_pos) {
            travel += 6;
        }
        travel -= current_pos;
        travel += positions[next_color];

        current_color = next_color;

        // For part 2
        instructions[positions[next_color]]++;
        total_instructions++;
    }

    printf("Part 1 travel: %d\n", travel);

    // Part 2
    travel = 0;
    u8 current_pos = 0;
    u32 instructions_consumed = 0;

    u32 accum_backward = 0;
    while (true) {
        if (instructions[current_pos]) {
            travel += (instructions[current_pos] * 6);
            travel -= accum_backward;
            accum_backward = 0;
        }

        instructions_consumed += instructions[current_pos];

        if (instructions_consumed >= total_instructions) {
            assert(instructions_consumed == total_instructions);
            break;
        }

        current_pos = (current_pos + 5) % 6;
        accum_backward++;
    }

    printf("Part 2 travel: %d\n", travel);
}
