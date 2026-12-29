// fileinit.cpp: opens the resource file (C:\work\winlib\Fileio.cpp).
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <io.h>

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
extern ResourceEntry *resource_list;
extern FILE *resource_index;
extern void *(__stdcall *global_alloc)(unsigned int flags, unsigned long size);
#define FILEIO "C:\\work\\winlib\\Fileio.cpp"

// FUNCTION: MENU 0x416400
int init_fileio(const char *index, const char *image)
{
    char name[20];
    long start;
    short count;
    int i;
    if (resource_open) {
        trace(" %s(%d) : warning : double call to init_fileio potential error.\n", FILEIO, 40);
        return 0;
    }
    resource_index = fopen(index, "rb");
    if (!resource_index) {
        fatal_error("%s(%d) : could not open <%s>", FILEIO, 47, index);
        return 1000;
    }
    fread(&count, 2, 1, resource_index);
    if (count <= 0) {
        fatal_error("%s(%d) : could not open <%s>", FILEIO, 58, index);
        return 1001;
    }
    resource_count = count;
    resource_list = (ResourceEntry *)global_alloc(0x40, resource_count * sizeof(ResourceEntry));
    if (!resource_list) {
        fatal_error(" %s(%d) : error not enough memory to allocate a file list\n", FILEIO, 70);
        return 2000;
    }
    for (i = 0; i < resource_count; i++) {
        fread(name, 20, 1, resource_index);
        fread(&start, 1, 4, resource_index);
        strcpy(resource_list[i].name, name);
        resource_list[i].start = start;
        if (ferror(resource_index)) {
            fatal_error(" %s(%d) : error while reading file list\n", FILEIO, 85);
            return 1001;
        }
    }
    close_file(resource_index);
    resource_file = fopen(image, "rb");
    if (!resource_file) {
        fatal_error("%s(%d) : could not open <%s>", FILEIO, 95, image);
        return 1000;
    }
    resource_end = _filelength(file_number(resource_file));
    trace("\xfe %s\n", image);
    trace(" %-*.*s %-*.*s\n", 20, 20, "Bestand", 10, 10, "Grootte");
    trace("%-*.*s\n", 33, 33, "------------------------------------------------");
    for (i = 0; i < resource_count - 1; i++) {
        resource_list[i].size = resource_list[i + 1].start - resource_list[i].start;
        trace(" %-*.*s %-*d\n", 20, 20, resource_list[i].name, 10, resource_list[i].size);
    }
    resource_list[i].size = resource_end - resource_list[i].start;
    trace(" %-*.*s %-*d\n", 20, 20, resource_list[i].name, 10, resource_list[i].size);
    trace("%-*.*s\n", 33, 33, "------------------------------------------------");
    resource_open = 1;
    return 0;
}
