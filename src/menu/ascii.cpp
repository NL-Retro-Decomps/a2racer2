// ascii.cpp: bitmap fonts.
// COMPILED BY: vc50sp1
#include <io.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>

#pragma auto_inline(off)

// FUNCTION: MENU 0x40d4b0
void trace(const char *fmt, ...);
// FUNCTION: MENU 0x40d650
void fatal_error(const char *fmt, ...);
// FUNCTION: MENU 0x40d8c0
const char *dd_error(long result);
// FUNCTION: MENU 0x40ddf0
void *lock_surface_pitch(void *surface, long *pitch);
// FUNCTION: MENU 0x40df10
void unlock_surface(void *surface, void *data);
// FUNCTION: MENU 0x40df80
struct FontSurface *create_surface(int width, int height);
// FUNCTION: MENU 0x416850
FILE *open_resource(const char *name);
// FUNCTION: MENU 0x418750
void put_color(unsigned long color, int bits, void *to);
extern "C" __declspec(dllimport) void *__stdcall GlobalAlloc(unsigned int flags, unsigned long size);

struct FontColourKey {
    unsigned long low, high;
};
struct FontSurface;
struct FontSurfaceMethods {
    void *slots[29];
    long (__stdcall *SetColorKey)(FontSurface *self, unsigned long flags, FontColourKey *key);
};
struct FontSurface {
    FontSurfaceMethods *lpVtbl;
};

struct Track {
    void *data;              // +0x00
    void *surface;           // +0x04
    long pitch;              // +0x08
    int height;              // +0x0c
    int f10, f14;
    int kind;                // +0x18
    int f1c;
};
extern Track *track_data;

struct GlyphImage {
    FontSurface *surface;    // +0x00
    int width;               // +0x04
    int height;              // +0x08
};
struct Glyph {
    GlyphImage *image;       // +0x00
    int picture;             // +0x04
    int kind;                // +0x08
};
struct Font {
    char name[100];          // +0x00
    int count;               // +0x64
    Glyph *glyphs;           // +0x68
    int f6c;                 // +0x6c
    int color;               // +0x70
    int color2;              // +0x74
    int pad78;               // +0x78
    int color3;              // +0x7c
    int width;               // +0x80
    int height;              // +0x84
    int f88;                 // +0x88
    int f8c;                 // +0x8c
    int loaded;              // +0x90
};
extern Font *current_font;
extern int font_set;
extern int font_cur_x;
extern int font_cur_y;
extern int font_f8c;
extern int font_f88;
extern int display_width;
extern int display_height;
extern int bpp_mode;
// GLOBAL: MENU 0x436cd0
extern unsigned long key_colour;
// GLOBAL: MENU 0x43ffa8
extern unsigned long f_43ffa8;
void blit_glyph(int surface, int c, int x, int y, int flags);
int convert_color(int color, int bpp);

// FUNCTION: MENU 0x40f580
void draw_text(int surface, int x, int y, const char *text);
// FUNCTION: MENU 0x40f6d0
void __stdcall recolor_font(int from, int to);

// FUNCTION: MENU 0x40ecb0
int get_font_color()
{
    if (!font_set)
        fatal_error(" %s(%d) : set a ascii set first, before querying its color\n", "C:\\work\\winlib\\ascii.cpp", 70);
    return current_font->color;
}

// FUNCTION: MENU 0x40ece0
Font *get_font()
{
    return current_font;
}

// FUNCTION: MENU 0x40ecf0
void set_font(Font *font)
{
    if (current_font != font) {
        current_font = font;
        if (font) {
            font_set = 1;
            font_f8c = font->f8c;
            font_f88 = font->f88;
        } else {
            font_set = 0;
            font_f8c = 0;
            font_f88 = 0;
        }
    }
}

// FUNCTION: MENU 0x40ed40
void *lock_glyph(int c, long *pitch)
{
    if (!font_set)
        fatal_error(" %s(%d) : current ascii set not defined\n", "C:\\work\\winlib\\ascii.cpp", 210);
    if (c < 0 || c >= current_font->count)
        fatal_error(" %s(%d) : index out of mem_image array failure %d\n", "C:\\work\\winlib\\ascii.cpp", 214, c);
    switch (current_font->glyphs[c].kind) {
    case 0:
        fatal_error(" %s(%d) : locking ascii char that is unavailable %d\n", "C:\\work\\winlib\\ascii.cpp", 219, c);
        break;
    case 1:
        return lock_surface_pitch(current_font->glyphs[c].image->surface, pitch);
    case 2:
        return lock_surface_pitch(track_data[current_font->glyphs[c].picture].surface, pitch);
    }
    return pitch;
}

// FUNCTION: MENU 0x40ee00
int unlock_glyph(int c, void *data)
{
    if (!font_set)
        fatal_error(" %s(%d) : current ascii set not defined\n", "C:\\work\\winlib\\ascii.cpp", 244);
    if (c < 0 || c >= current_font->count)
        fatal_error(" %s(%d) : index out of mem_image array failure %d\n", "C:\\work\\winlib\\ascii.cpp", 247, c);
    switch (current_font->glyphs[c].kind) {
    case 0:
        fatal_error(" %s(%d) : unlocking ascii char that is unavailable %d\n", "C:\\work\\winlib\\ascii.cpp", 252, c);
        break;
    case 1:
        unlock_surface(current_font->glyphs[c].image->surface, data);
        return 0;
    case 2:
        unlock_surface(track_data[current_font->glyphs[c].picture].surface, data);
        return 0;
    }
    return 0;
}

// FUNCTION: MENU 0x40eec0
int load_font(Font *font)
{
    unsigned char avail[256];
    long pitch;
    short w, h, c1, c2;
    int i, x;
    Font *old;
    void *skip_buf;
    FontColourKey key;
    FILE *file = open_resource(font->name);
    if (!file)
        return 1000;
    trace("resetting data\n");
    memset(avail, 0, sizeof(avail));
    trace("reading init data\n");
    fread(avail, 1, 256, file);
    fread(&w, 1, 2, file);
    fread(&h, 1, 2, file);
    fread(&c1, 1, 2, file);
    fread(&c2, 1, 2, file);
    trace("reading init data done\n");
    font->width = w;
    font->height = h;
    font->color = c1;
    font->color2 = c2;
    font->f88 = 0;
    font->f8c = 0;
    font->f6c = 1;
    font->count = 256;
    font->glyphs = (Glyph *)GlobalAlloc(0x40, 256 * sizeof(Glyph));
    if (!font->glyphs)
        return 2000;
    for (i = 0; i < 256; i++) {
        font->glyphs[i].image = (GlyphImage *)GlobalAlloc(0x40, sizeof(GlyphImage));
        if (!font->glyphs[i].image)
            return 2000;
    }
    skip_buf = GlobalAlloc(0x40, font->height * font->width);
    if (!skip_buf)
        return 2000;
    old = get_font();
    set_font(font);
    trace("resetting types\n");
    for (i = 0; i < 256; i++)
        current_font->glyphs[i].kind = 0;
    trace("reading char data\n");
    for (i = 0; i < 256; i++) {
        if (!avail[i]) {
            trace("[%d] not available\n", i);
            fread(skip_buf, font->height * font->width, 1, file);
            current_font->glyphs[i].kind = 0;
        } else {
            trace("[%d] WEL available\n", i);
            current_font->glyphs[i].image->width = font->width;
            current_font->glyphs[i].image->height = font->height;
            current_font->glyphs[i].kind = 1;
            trace("creating surface %d (%d,%d)\n", i, current_font->glyphs[i].image->width, current_font->glyphs[i].image->height);
            current_font->glyphs[i].image->surface = create_surface(current_font->glyphs[i].image->width, current_font->glyphs[i].image->height);
            if (!current_font->glyphs[i].image->surface)
                return 2000;
            switch (bpp_mode) {
            default:
                key.low = key.high = convert_color(key_colour, 8);
                break;
            case 4:
                key.low = key.high = convert_color(f_43ffa8, 24);
                break;
            case 0:
                key.low = key.high = key_colour;
                break;
            }
            trace("color keying surface %d (%d,%d)\n", i, current_font->glyphs[i].image->width, current_font->glyphs[i].image->height);
            long result = current_font->glyphs[i].image->surface->lpVtbl->SetColorKey(current_font->glyphs[i].image->surface, 8, &key);
            if (result)
                fatal_error(" %s(%d) : failed to set color key(%s)\n", "C:\\work\\winlib\\ascii.cpp", 410, dd_error(result));
            trace("Reading data to surface %d (%d,%d)\n", i, current_font->glyphs[i].image->width, current_font->glyphs[i].image->height);
            unsigned char *data = (unsigned char *)lock_glyph(i, &pitch);
            switch (bpp_mode) {
            case 4: {
                for (int y = 0; y < font->height; y++) {
                    unsigned short *to = (unsigned short *)data;
                    for (x = 0; x < font->width; x++) {
                        unsigned char b, g, r;
                        fread(&b, 1, 1, file);
                        fread(&g, 1, 1, file);
                        fread(&r, 1, 1, file);
                        *to++ = (unsigned short)convert_color((r << 8 | g) << 8 | b, 24);
                    }
                    data += pitch;
                }
                break;
            }
            case 1: {
                for (int y = 0; y < font->height; y++) {
                    unsigned short *to = (unsigned short *)data;
                    for (x = 0; x < font->width; x++) {
                        unsigned char c;
                        fread(&c, 1, 1, file);
                        *to++ = (unsigned short)convert_color(c, 8);
                    }
                    data += pitch;
                }
                break;
            }
            case 2: {
                for (int y = 0; y < font->height; y++) {
                    unsigned char *to = data;
                    for (x = 0; x < font->width; x++) {
                        unsigned char c;
                        fread(&c, 1, 1, file);
                        put_color(c, 8, to);
                        to += 3;
                    }
                    data += pitch;
                }
                break;
            }
            case 0: {
                for (int y = 0; y < font->height; y++) {
                    fread(data, 1, font->width, file);
                    data += pitch;
                }
                break;
            }
            }
            unlock_glyph(i, data);
            if (ferror(file))
                return 1001;
        }
    }
    current_font->loaded = 1111;
    set_font(old);
    return 0;
}

// FUNCTION: MENU 0x40f4f0
void set_font_color(int color)
{
    if (color != current_font->color) {
        recolor_font(current_font->color, color);
        current_font->color = color;
    }
}

// FUNCTION: MENU 0x40f520
void set_font_color2(int color)
{
    if (color != current_font->color2) {
        recolor_font(current_font->color2, color);
        current_font->color2 = color;
    }
}

// FUNCTION: MENU 0x40f550
void set_font_color3(int color)
{
    if (color != current_font->color3) {
        recolor_font(current_font->color3, color);
        current_font->color3 = color;
    }
}

// FUNCTION: MENU 0x40f580
void draw_text(int surface, int x, int y, const char *text)
{
    font_cur_y = y;
    font_cur_x = x;
    while (*text) {
        int c = (unsigned char)*text;
        if (c < current_font->count) {
            int h = current_font->glyphs[c].image->height;
            int w = current_font->glyphs[c].image->width;
            switch (c) {
            case '\t':
                font_cur_x += w + font_f88;
                text++;
                break;
            case '\n':
                text++;
                if (font_cur_y + h + font_f8c >= display_height)
                    return;
                font_cur_y += h + font_f8c;
                font_cur_x = 0;
                break;
            default:
                if (current_font->glyphs[c].kind == 1) {
                    text++;
                    blit_glyph(surface, c, font_cur_x, font_cur_y, 0);
                } else
                    text++;
                font_cur_x += w + font_f88;
                break;
            }
            if (font_cur_x > display_width)
                return;
        } else
            text++;
    }
}

// FUNCTION: MENU 0x40f670
int print_text(int surface, int x, int y, const char *fmt, ...)
{
    char text[400];
    va_list args;
    va_start(args, fmt);
    int n = vsprintf(text, fmt, args);
    va_end(args);
    draw_text(surface, x, y, text);
    return n;
}

// FUNCTION: MENU 0x40f6d0
void __stdcall recolor_font(int from, int to)
{
    get_font();
    for (int c = 0; c < 256; c++) {
        if (current_font->glyphs[c].kind) {
            long pitch;
            unsigned char *buf = (unsigned char *)lock_glyph(c, &pitch);
            switch (bpp_mode) {
            case 0:
                {
                    for (int y = 0; y < current_font->glyphs[c].image->height; y++) {
                        for (int x = 0; x < current_font->glyphs[c].image->width; x++) {
                            if (buf[x] == (unsigned char)from)
                                buf[x] = (unsigned char)to;
                        }
                        buf += pitch;
                    }
                }
                break;
            case 1:
                {
                    int from16 = convert_color(from, 8);
                    int to16 = convert_color(to, 8);
                    for (int y = 0; y < current_font->glyphs[c].image->height; y++) {
                        unsigned short *p = (unsigned short *)buf;
                        for (int x = 0; x < current_font->glyphs[c].image->width; x++) {
                            if (*p == (unsigned short)from16)
                                *p = (unsigned short)to16;
                            p++;
                        }
                        buf += pitch;
                    }
                }
                break;
            }
            unlock_glyph(c, buf);
        }
    }
}

// FUNCTION: MENU 0x40f830
int text_width(const char *text)
{
    int n = strlen(text);
    int width = 0;
    for (int i = 0; i < n; i++)
        width += current_font->glyphs[(unsigned char)text[i]].image->width;
    if (n > 0)
        width += (n - 1) * current_font->f88;
    return width;
}

// FUNCTION: MENU 0x40f890
int text_width_n(const char *text, int max_len)
{
    int n = strlen(text);
    int width = 0;
    if (n > max_len)
        n = max_len;
    for (int i = 0; i < n; i++)
        width += current_font->glyphs[(unsigned char)text[i]].image->width;
    return width + n * current_font->f88;
}

// FUNCTION: MENU 0x40f8f0
int text_height(const char *text)
{
    return current_font->height;
}
