// text.cpp: word-wrapped text helpers in menu.dat (0x40d0f0..0x40d400).
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#pragma auto_inline(off)

// FUNCTION: MENU 0x40d4b0
void trace(const char *fmt, ...);
// FUNCTION: MENU 0x40f670
int print_text(int surface, int x, int y, const char *fmt, ...);

struct GlyphImage {
    void *surface;
    int width;
    int height;
};
struct Glyph {
    GlyphImage *image;
    int picture;
    int kind;
};
struct Font {
    char pad00[0x64];
    int count;
    Glyph *glyphs;
};
extern Font *current_font;

// FUNCTION: MENU 0x40d0f0
int text_chars_width(void *unused, int n)
{
    return current_font->glyphs['a'].image->width * n;
}

// FUNCTION: MENU 0x40d110
int text_char_height()
{
    return current_font->glyphs['a'].image->height;
}

// FUNCTION: MENU 0x40d2a0
int txt_get_word(const unsigned char *src, char *dst);
// FUNCTION: MENU 0x40d330
int txt_has_leading_newline(const unsigned char *s);
// FUNCTION: MENU 0x40d3a0
const unsigned char *txt_skip_whitespace(const unsigned char *s);
// FUNCTION: MENU 0x40d400
int txt_count_lines(const unsigned char *text);

// FUNCTION: MENU 0x40d130
int draw_wrapped_text(int focus, int x, int y, int width, const char *fmt, ...)
{
    char buf[1024];
    char word[64];
    int cur_y = y;
    int max_x = x + width;
    int lines = 1;
    va_list args;
    va_start(args, fmt);
    _vsnprintf(buf, 1024, fmt, args);
    va_end(args);
    int len = strlen(buf);
    int cur_x = x;
    int pos = 0;
    while (pos < len) {
        pos += txt_get_word((const unsigned char *)(buf + pos), word);
        int w = text_chars_width(word, strlen(word));
        const char *p = word;
        if (cur_x + w >= max_x || txt_has_leading_newline((const unsigned char *)word)) {
            int nl = txt_has_leading_newline((const unsigned char *)word) ? txt_count_lines((const unsigned char *)word) : 1;
            lines += nl;
            cur_x = x;
            cur_y += text_char_height() * nl;
            p = (const char *)txt_skip_whitespace((const unsigned char *)word);
            w = text_chars_width((void *)p, strlen(p));
        }
        print_text(focus, cur_x, cur_y, p);
        cur_x += w;
    }
    return lines;
}

// FUNCTION: MENU 0x40d2a0
int txt_get_word(const unsigned char *src, char *dst)
{
    short i = 0;
    int started = 0;
    int done = 0;
    while (!done) {
        switch (src[i]) {
        case '\0':
            if (started)
                goto done_word;
            dst[i] = src[i];
            i++;
            break;
        case '\t':
        case '\n':
            if (started)
                goto done_word;
            dst[i] = src[i];
            i++;
            break;
        case ' ':
            if (started)
                goto done_word;
            dst[i] = src[i];
            i++;
            break;
        default:
            dst[i] = src[i];
            started = 1;
            i++;
            break;
        }
    }
done_word:
    dst[i] = '\0';
    return i;
}

// FUNCTION: MENU 0x40d330
int txt_has_leading_newline(const unsigned char *s)
{
    short i = 0;
    const unsigned char *p = s;
    int done = 0;
    while (!done) {
        switch (p[i]) {
        case '\0':
            break;
        case '\t':
            break;
        case '\n':
            return 1;
        case ' ':
            break;
        default:
            return 0;
        }
        i++;
    }
    return 0;
}

// FUNCTION: MENU 0x40d3a0
const unsigned char *txt_skip_whitespace(const unsigned char *s)
{
    do {
        switch (*s) {
        case '\0':
            break;
        case '\t':
        case '\n':
            break;
        case ' ':
            break;
        default:
            return s;
        }
        s++;
    } while (1);
}

// FUNCTION: MENU 0x40d400
int txt_count_lines(const unsigned char *text)
{
    const unsigned char *s = text;
    int count = 0;
    trace("txt_count_lines ( %s )", text);
    do {
        switch (*s) {
        case '\n':
            count++;
            break;
        case '\0':
            break;
        case '\t':
            break;
        case ' ':
            break;
        default:
            trace("counted txt_count_lines ( %s ) = %d", text, count);
            return count;
        }
        s++;
    } while (1);
}
