
typedef struct IdNode IdNode;
struct IdNode {
    IdNode *next;
    u32 id;
    u32 freq;
};

typedef struct IdSlot IdSlot;
struct IdSlot {
    IdNode *first;
    IdNode *last;
};

typedef struct IdMap IdMap;
struct IdMap {
    IdSlot *table;
    u32 n;

    IdNode *top3[3];
};

void day1(String8 in) {
    Arena *arena = arena_alloc();
    IdMap ids = {0};
    ids.n = 256;
    ids.table = push_array(arena, IdSlot, ids.n);  

    char *cur = in.str;
    while (cur != (char *)(in.str + in.size)) {
        u32 size = 0;

        while (!u8_is_whitespace(*(cur + size))) {
            size++;
        }

        u32 id;
        bool parse_result = u32_from_str8(str8(cur, size), &id);
        assert(parse_result);

        IdSlot *slot = &ids.table[id % ids.n];
        IdNode *id_n = slot->first;
        while (id_n && id_n->id != id) {
            id_n = id_n->next;
        }

        if (!id_n) {
            id_n = push_struct(arena, IdNode);
            id_n->id = id;
            id_n->freq = 0;
            SLL_PushBack(slot->first, slot->last, id_n);
        }

        id_n->freq++;

        // Part 1
        {
            IdNode *new_n = id_n;
            bool moving = false;
            for (int i = 0; i < 3 && new_n; i++) {
                IdNode *comp_n = ids.top3[i];
                if (moving) {
                    ids.top3[i] = new_n;
                    new_n = comp_n;
                    continue;
                }

                if (!comp_n) {
                    ids.top3[i] = new_n;
                    break;
                }

                if (comp_n->id == new_n->id) {
                    break;
                }

                if (new_n->freq > comp_n->freq) {
                    ids.top3[i] = new_n;
                    new_n = comp_n;
                    moving = true;
                }
            }
        }

        cur = cur + size;

        while (u8_is_whitespace(*cur)) {
            cur++;
        }
    }

    // Part 1
    {
        u32 result = 1;
        for (int i = 0; i < 3; i++) {
            IdNode *id_n = ids.top3[i];
            if (id_n) {
                printf("[%d]: %u, %u times\n", i, id_n->id, id_n->freq);
            }
            result *= id_n->id;
        }
        printf("part 1: %u\n", result);
    }

    // Part 2
    {
        IdNode *bot3[3] = {0};
        for (u32 i = 0; i < ids.n; i++) {
            IdSlot *slot = &ids.table[i];
            for (IdNode *id_n = slot->first;
                    id_n != 0; 
                    id_n = id_n->next) {
                for (u32 boti = 0; boti < 3; boti++) {
                    IdNode *bot_n = bot3[boti];
                    if (!bot_n) {
                        bot3[boti] = id_n;
                        break;
                    }

                    if (id_n->freq < bot_n->freq) {
                        for (u32 botj = 3; botj > boti; botj--) {
                            bot3[botj] = bot3[botj - 1];
                        }

                        bot3[boti] = id_n;
                        break;
                    }
                }
            }
        }

        u32 result = 1;
        for (int i = 0; i < 3; i++) {
            IdNode *id_n = bot3[i];
            if (id_n) {
                printf("[%d]: %u, %u times\n", i, id_n->id, id_n->freq);
            }
            result *= id_n->id;
        }
        printf("part 2: %u\n", result);
    }
}
