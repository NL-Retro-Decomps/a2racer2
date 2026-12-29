// rcpcx.cpp: PCX pictures from the resource file (C:\work\winlib\Rcpcx.cpp).
#include <stdio.h>

// FUNCTION: MENU 0x40d650
void fatal_error(const char *fmt, ...);
// FUNCTION: MENU 0x40d4b0
void trace(const char *fmt, ...);
// FUNCTION: MENU 0x416850
FILE *open_resource(const char *name);
// FUNCTION: MENU 0x4169c0
void close_resource(FILE *file);
// FUNCTION: MENU 0x4166f0
int seek_resource(FILE *file, long offset, int from);
extern unsigned char *palette_entries;
// FUNCTION: MENU 0x418c60
void set_palette(unsigned char *entries, int from, int count);
// FUNCTION: MENU 0x4185a0
unsigned long palette_color(unsigned long colour, int bits);

// GLOBAL: MENU 0x439108
extern int transparent_index;
extern int keep_transparent;
extern int transparent_r;
extern int transparent_g;
extern int transparent_b;
extern int f_4eacbc;
extern int display_height;

struct SurfaceC;
extern SurfaceC *back_buffer;
extern SurfaceC *front_buffer;
extern SurfaceC *third_surface;
extern int back_pitch;
extern int front_pitch;
extern int third_pitch;

// FUNCTION: MENU 0x40df60
void restore_surface(SurfaceC *surface);
// FUNCTION: MENU 0x40dc20
void *lock_focus(int focus);
// FUNCTION: MENU 0x40de70
void unlock_focus(int focus, void *data);

extern "C" void *memset(void *to, int value, unsigned int n);
#pragma intrinsic(memset)

struct PcxHeader {
    char maker;              // +0x00
    char version;            // +0x01
    char encoding;           // +0x02
    char bits;               // +0x03
    short left, top;         // +0x04
    short right, bottom;     // +0x08
    char pad0c[0x36];
    short bytes_per_line;    // +0x42
    char pad44[0x3c];
};
struct Dot24 {
    unsigned char b, g, r;
};
#define RCPCX "C:\\work\\winlib\\Rcpcx.cpp"

#pragma auto_inline(off)

// FUNCTION: MENU 0x413850
int read_pcx_palette(FILE *file, unsigned char *data)
{
    int r, g, b;
    int i;
    seek_resource(file, -768, SEEK_END);
    fread(data, 768, 1, file);
    if (ferror(file))
        fatal_error(" %s(%d) : error reading\n", RCPCX, 292);
    for (i = 0; i < 256; i++) {
        palette_entries[i * 4] = data[i * 3];
        palette_entries[i * 4 + 1] = data[i * 3 + 1];
        palette_entries[i * 4 + 2] = data[i * 3 + 2];
        if (i == transparent_index) {
            data[i * 3] = transparent_r;
            palette_entries[i * 4] = transparent_r;
            data[i * 3 + 1] = transparent_g;
            palette_entries[i * 4 + 1] = transparent_g;
            data[i * 3 + 2] = transparent_b;
            palette_entries[i * 4 + 2] = transparent_b;
            r = palette_entries[i * 4];
            g = palette_entries[i * 4 + 1];
            b = palette_entries[i * 4 + 2];
        }
    }
    if (keep_transparent) {
        for (i = 0; i < 256; i++) {
            if (i != transparent_index && r == palette_entries[i * 4] && g == palette_entries[i * 4 + 1] && b == palette_entries[i * 4 + 2]) {
                palette_entries[i * 4] = transparent_r + 1;
                data[i * 3] = transparent_r + 1;
            }
        }
    }
    return 0;
}

// FUNCTION: MENU 0x4139c0
int load_pcx_screen(int focus, const char *name, int flags)
{
    PcxHeader header;
    unsigned char colours[768];
    SurfaceC *surface;
    unsigned char *row;
    int height;
    unsigned long colour;
    int pitch;
    int x, y, i, n, rows, bytes, width;
    FILE *file = open_resource(name);
    if (!file)
        return 1000;
    if (flags & 2)
        read_pcx_palette(file, colours);
    seek_resource(file, 0, 0);
    fread(&header, 128, 1, file);
    if (ferror(file)) {
        fclose(file);
        return 1001;
    }
    if ((flags & 1) && header.maker == 10 && header.version == 5) {
        height = header.bottom - header.top + 1;
        width = header.right - header.left + 1;
        if (height > display_height)
            height = display_height;
        trace("bpl %d, width %d\n", header.bytes_per_line, width);
        bytes = header.bytes_per_line;
        rows = height;
        if (rows >= display_height)
            rows = display_height;
        switch (focus) {
        default:
            fatal_error(" %s(%d) : unidentified focus error (%d).\n", RCPCX, 167, focus);
            break;
        case 2:
            pitch = third_pitch;
            surface = third_surface;
            break;
        case 1:
            pitch = front_pitch;
            surface = front_buffer;
            break;
        case 0:
            pitch = back_pitch;
            surface = back_buffer;
            break;
        }
        restore_surface(surface);
        switch (f_4eacbc) {
        case 2:
            row = (unsigned char *)lock_focus(focus);
            for (y = 0; y < rows; y++) {
                x = 0;
                do {
                    unsigned char c = fgetc(file);
                    if ((c & 0xc0) == 0xc0) {
                        n = c & 0x3f;
                        c = fgetc(file);
                        colour = palette_color(c, 8);
                        for (i = 0; i < n; i++)
                            ((Dot24 *)row)[x++] = *(Dot24 *)&colour;
                    } else {
                        colour = palette_color(c, 8);
                        ((Dot24 *)row)[x++] = *(Dot24 *)&colour;
                    }
                } while (x < bytes);
                row += pitch;
            }
            unlock_focus(focus, row);
            break;
        case 1:
            row = (unsigned char *)lock_focus(focus);
            for (y = 0; y < rows; y++) {
                x = 0;
                do {
                    unsigned char c = fgetc(file);
                    if ((c & 0xc0) == 0xc0) {
                        n = c & 0x3f;
                        c = fgetc(file);
                        unsigned short dot = palette_color(c, 8);
                        for (i = 0; i < n; i++)
                            ((unsigned short *)row)[x++] = dot;
                    } else {
                        int dot = palette_color(c, 8);
                        ((unsigned short *)row)[x++] = dot;
                    }
                } while (x < bytes);
                row += pitch;
            }
            unlock_focus(focus, row);
            break;
        case 0:
            row = (unsigned char *)lock_focus(focus);
            for (y = 0; y < rows; y++) {
                x = 0;
                do {
                    unsigned char c = fgetc(file);
                    if ((c & 0xc0) == 0xc0) {
                        n = c & 0x3f;
                        c = fgetc(file);
                        memset(row + x, c, n);
                        x += n;
                    } else {
                        row[x++] = c;
                    }
                } while (x < bytes);
                row += pitch;
            }
            unlock_focus(focus, row);
            break;
        }
    }
    if ((flags & 6) == 6)
        set_palette(palette_entries, 0, 256);
    close_resource(file);
    return 0;
}
