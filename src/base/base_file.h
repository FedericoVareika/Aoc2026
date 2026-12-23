#ifndef BASE_FILE_H
#define BASE_FILE_H

String8 read_entire_file(Arena *arena, char *filename);
bool write_entire_file(char *filename, String8 content);

#endif // BASE_FILE_H
