// pformat.cpp: the screen's pixel format (C:\work\winlib\Pformat.cpp).
#include <math.h>
#include <windows.h>
#include <string.h>
#include <stdio.h>
#include <ddraw.h>
#include "com.h"

struct PixelFormat {
    unsigned long size;      // +0x00
    unsigned long flags;     // +0x04
    unsigned long fourcc;    // +0x08
    unsigned long bits;      // +0x0c
    unsigned long r, g, b;   // +0x10
    unsigned long a;         // +0x1c
};
struct SurfaceC;
struct SurfaceMethods {
    void *slots[21];
    long (__stdcall *GetPixelFormat)(SurfaceC *self, PixelFormat *format);  // +0x54
};
struct SurfaceC {
    SurfaceMethods *lpVtbl;
};
extern SurfaceC *back_buffer;
// FUNCTION: MENU 0x40d8c0
const char *dd_error(long result);
// FUNCTION: MENU 0x40df60
void restore_surface(SurfaceC *);

struct PaletteEntry {
    unsigned char r, g, b, flags;
};
extern PaletteEntry *palette_entries;
extern int f_4eacc0;
extern int f_4eacbc;
extern unsigned long f_4eac14;
extern int display_bits;
// GLOBAL: MENU 0x439108
extern int transparent_index;
extern int transparent_r;
extern int transparent_g;
extern int transparent_b;

PixelFormat pixel_format;
int pixel_format_known;
int r_bits;
int g_bits;
int b_bits;
int r_mask;
int g_mask;
int b_mask;
int r_shift;
int g_shift;
int b_shift;
int r_pos;
int g_pos;
int b_pos;

#define PFORMAT "C:\\work\\winlib\\Pformat.cpp"
#define NEED_FORMAT(line) if (!pixel_format_known) fatal_error(" %s(%d) : error please use get_xvga_pixel_format first\n", PFORMAT, line)

// FUNCTION: MENU 0x418450
unsigned long rgb_color(unsigned long rgb)
{
    int g, b, r;
    NEED_FORMAT(229);
    switch (display_bits) {
    case 8:
        fatal_error("%s (%d): Translation from 24 bits to 8 bit palettized not supported.\n", PFORMAT, 238);
        break;
    case 16:
    case 24:
        if (rgb == f_4eac14) {
            r = transparent_r;
            g = transparent_g;
            b = transparent_b;
        } else {
            r = rgb & 0xff;
            if (f_4eacc0)
                r = r * r / 256;
            r >>= r_shift;
            g = (rgb >> 8) & 0xff;
            if (f_4eacc0)
                g = g * g / 256;
            g >>= g_shift;
            b = (rgb >> 16) & 0xff;
            if (f_4eacc0)
                b = b * b / 256;
            b >>= b_shift;
        }
        if (r == transparent_r && g == transparent_g && b == transparent_b && rgb != f_4eac14) {
            if (r)
                r--;
            else
                r = 1;
        }
        rgb = (r << r_pos) + (g << g_pos) + (b << b_pos);
        break;
    }
    return rgb;
}

// FUNCTION: MENU 0x4185a0
unsigned long palette_color(unsigned long colour, int bits)
{
    int r, g, b;
    NEED_FORMAT(310);
    switch (bits) {
    case 24:
        return (short)rgb_color(colour);
    case 16:
        if (display_bits == 8) {
            fatal_error("not yet supported\n");
            return colour;
        } else if (display_bits == 16)
            return colour;
        else if (display_bits == 24)
            return colour;
        break;
    case 8:
        if (display_bits == 8)
            return colour;
        else if (display_bits == 16) {
            r = palette_entries[colour].r;
            if (f_4eacc0)
                r = r * r / 256;
            g = palette_entries[colour].g;
            if (f_4eacc0)
                g = g * g / 256;
            b = palette_entries[colour].b;
            if (f_4eacc0)
                b = b * b / 256;
            r >>= r_shift;
            g >>= g_shift;
            b >>= b_shift;
            if (colour != transparent_index && r == transparent_r && g == transparent_g && b == transparent_b)
                r = transparent_r + 1;
            return (g << g_pos) + (b << b_pos) + (r << r_pos);
        } else if (display_bits == 24)
            return (palette_entries[colour].r << 16) | (palette_entries[colour].g << 8) | palette_entries[colour].b;
        break;
    }
    return 0;
}

// FUNCTION: MENU 0x418750
void put_color(unsigned long colour, int bits, void *to)
{
    NEED_FORMAT(391);
    switch (bits) {
    case 8:
        if (display_bits == 8)
            *(unsigned char *)to = (unsigned char)colour;
        else if (display_bits == 16) {
            long c;
            unsigned long r = palette_entries[colour].r;
            r >>= r_shift;
            unsigned long g = palette_entries[colour].g;
            g >>= g_shift;
            unsigned long b = palette_entries[colour].b;
            b >>= b_shift;
            c = (r << r_pos) + (g << g_pos) + (b << b_pos);
            *(unsigned short *)to = (unsigned short)c;
        } else if (display_bits == 24) {
            ((unsigned char *)to)[2] = palette_entries[colour].r;
            ((unsigned char *)to)[1] = palette_entries[colour].g;
            ((unsigned char *)to)[0] = palette_entries[colour].b;
        }
        break;
    case 16:
        if (display_bits == 8)
            fatal_error("not yet supported\n");
        else if (display_bits == 16)
            *(unsigned short *)to = (unsigned short)colour;
        else if (display_bits == 24) {
            int r = ((int)colour & r_mask) >> r_pos;
            int g = ((int)colour & g_mask) >> g_pos;
            int b = ((int)colour & b_mask) >> b_pos;
            ((unsigned char *)to)[2] = r << r_shift;
            ((unsigned char *)to)[1] = g << g_shift;
            ((unsigned char *)to)[0] = b << b_shift;
        }
        break;
    case 24:
        if (display_bits == 16)
            *(unsigned short *)to = (unsigned short)rgb_color(colour);
        else
            fatal_error("%s (%d): Translation from 24 bits to % bits not supported.\n", PFORMAT, 457, display_bits);
        break;
    }
}

// FUNCTION: MENU 0x418920
void find_pixel_format()
{
    int m, n;
    restore_surface(back_buffer);
    memset(&pixel_format, 0, sizeof(pixel_format));
    pixel_format.size = sizeof(pixel_format);
    long result = back_buffer->lpVtbl->GetPixelFormat(back_buffer, &pixel_format);
    if (result)
        fatal_error(" %s(%d) : unable to get pixelformat (%s).", PFORMAT, 494, dd_error(result));
    if (pixel_format.flags & 0x20) {
        pixel_format_known = 1;
        f_4eacbc = 0;
        return;
    }
#define SHIFTS(mask, m_mask, m_pos, m_bits, m_shift) \
    m = mask; \
    n = 0; \
    while (!(m & 1)) { m >>= 1; n++; } \
    m_pos = n; \
    n = 0; \
    while (m & 1) { m >>= 1; n++; } \
    m_bits = n; \
    m_shift = 8 - n; \
    m_mask = mask;
    SHIFTS(pixel_format.r, r_mask, r_pos, r_bits, r_shift)
    SHIFTS(pixel_format.g, g_mask, g_pos, g_bits, g_shift)
    SHIFTS(pixel_format.b, b_mask, b_pos, b_bits, b_shift)
    pixel_format_known = 1;
}
