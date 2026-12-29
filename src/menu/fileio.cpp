// fileio.cpp: resource file I/O (C:\work\winlib\Fileio.cpp).
#include <stdio.h>
#include <stdlib.h>

// FUNCTION: MENU 0x40d650
void fatal_error(const char *fmt, ...);
// FUNCTION: MENU 0x40d4b0
void trace(const char *fmt, ...);
int close_file(void *file);
int file_number(void *file);
extern int resource_open;
extern FILE *resource_file;
struct ResourceEntry {
    char name[20];           // +0x00
    int start;               // +0x14
    int size;                // +0x18
};
extern int resource_count;
extern long resource_end;
extern long resource_start;
int compare_names(const char *a, const char *b);
extern ResourceEntry *resource_list;
extern void *(__stdcall *global_free)(void *data);

// FUNCTION: MENU 0x4166f0
int seek_resource(FILE *file, long offset, int from)
{
    if (!file)
        fatal_error("%s(%d) : null ptr assignment !", "C:\\work\\winlib\\Fileio.cpp", 143);
    if (!resource_open)
        return fseek(file, offset, from);
    int resource = file_number(resource_file);
    if (file_number(file) != resource)
        return fseek(file, offset, from);
    switch (from) {
    case SEEK_SET:
        if (offset + resource_start > resource_end || offset + resource_start < resource_start) {
            fatal_error("%s(%d) : fseeking past end or begin of file!", "C:\\work\\winlib\\Fileio.cpp", 165);
            return 1001;
        }
        return fseek(resource_file, offset + resource_start, SEEK_SET);
    case SEEK_CUR:
        return fseek(resource_file, resource_start + offset, SEEK_SET);
    case SEEK_END:
        if (offset + resource_end > resource_end) {
            fatal_error("%s(%d) : fseeking past end file! (%d,%d,%d)", "C:\\work\\winlib\\Fileio.cpp", 173, resource_start, resource_end, offset);
            return 1001;
        }
        return fseek(resource_file, offset + resource_end, SEEK_SET);
    default:
        fatal_error("%s(%d) : illegal fseek cmd.\n", "C:\\work\\winlib\\Fileio.cpp", 180);
        return 1001;
    }
}

// FUNCTION: MENU 0x416850
FILE *open_resource(const char *name)
{
    if (!resource_open) {
        FILE *f = fopen(name, "rb");
        if (!f) {
            trace(" %s(%d)  : file open failed [%s]\n", "C:\\work\\winlib\\Fileio.cpp", 245, name);
            return 0;
        }
        trace(" %s(%d)  : file open succeeded [%s]\n", "C:\\work\\winlib\\Fileio.cpp", 248, name);
        return f;
    }
    int i;
    for (i = 0; i < resource_count; i++)
        if (!compare_names(resource_list[i].name, name)) {
            resource_start = resource_list[i].start;
            resource_end = resource_list[i].size + resource_start;
            break;
        }
    int n = (short)resource_count;
    if (i == n) {
        FILE *f = fopen(name, "rb");
        if (!f) {
            trace(" %s(%d)  : file open failed [%s]\n", "C:\\work\\winlib\\Fileio.cpp", 287, name);
            return 0;
        }
        trace(" %s(%d)  : file open succeeded [%s]\n", "C:\\work\\winlib\\Fileio.cpp", 290, name);
        return f;
    }
    trace(" %s(%d)  : file open succeeded [%s] %d/%d pos %d %d %d\n", "C:\\work\\winlib\\Fileio.cpp", 296, name, i, n, resource_start, file_number(resource_file), fseek(resource_file, resource_start, 0));
    return resource_file;
}

// FUNCTION: MENU 0x4169c0
void close_resource(void *file)
{
    if (!file) {
        fatal_error("%s(%d) : null ptr assignment !", "C:\\work\\winlib\\Fileio.cpp", 312);
        return;
    }
    if (!resource_open) {
        trace(" %s(%d)  : file close\n", "C:\\work\\winlib\\Fileio.cpp", 318);
        close_file(file);
        return;
    }
    int resource = file_number(resource_file);
    if (file_number(file) == resource) {
        if (!resource_open)
            fatal_error(" %s(%d) : unopened resource file access!", "C:\\work\\winlib\\Fileio.cpp", 325);
    } else
        close_file(file);
}

// FUNCTION: MENU 0x416a60
void exit_fileio()
{
    if (resource_open) {
        if (global_free(resource_list)) {
            fatal_error(" %s(%d) : failure to free file list\n", "C:\\work\\winlib\\Fileio.cpp", 347);
            return;
        }
        close_file(resource_file);
        resource_open = 0;
    }
}
