// clipblit.cpp: drawing limits and blitting (C:\work\winlib\Clipblit.cpp).
#include <windows.h>
#include <stdio.h>
#include <ddraw.h>

// FUNCTION: MENU 0x40d650
void fatal_error(const char *fmt, ...);
// FUNCTION: MENU 0x40d4b0
void trace(const char *fmt, ...);
// FUNCTION: MENU 0x40d8c0
const char *dd_error(long result);

extern int display_width;
extern int display_height;
extern int clip_bottom;
extern int clip_right;
extern int clip_left;
extern int clip_top;
extern int clip_set;

#define CLIPBLIT "C:\\work\\winlib\\Clipblit.cpp"

// FUNCTION: MENU 0x411f40
void set_clip(int left, int top, int right, int bottom)
{
    if (left < 0 || left > right)
        fatal_error(" %s(%d) : illegal clipping limit top x.", CLIPBLIT, 59);
    if (top < 0 || top > bottom)
        fatal_error(" %s(%d) : illegal clipping limit top y.", CLIPBLIT, 62);
    if (right > display_width)
        fatal_error(" %s(%d) : illegal clipping limit bottom x.", CLIPBLIT, 65);
    if (bottom > display_height)
        fatal_error(" %s(%d) : illegal clipping limit bottom y.", CLIPBLIT, 68);
    clip_left = left;
    clip_top = top;
    clip_right = right;
    clip_bottom = bottom;
    clip_set = 1;
}

struct ClipSurfaceDescription {
    unsigned long size;      // +0x00
    unsigned long flags;     // +0x04
    long height;             // +0x08
    long width;              // +0x0c
    char pad10[0x5c];
};
struct ClipSurface;
struct ClipSurfaceMethods {
    void *slots[5];
    long (__stdcall *Blt)(ClipSurface *self, void *to, ClipSurface *from, void *part, unsigned long flags, void *effects); // +0x14
    void *slots18[16];
    long (__stdcall *GetSurfaceDesc)(ClipSurface *self, ClipSurfaceDescription *d); // +0x58
    void *slot5c;
    long (__stdcall *IsLost)(ClipSurface *self);                             // +0x60
    void *slots64[2];
    long (__stdcall *Restore)(ClipSurface *self);                            // +0x6c
};
struct ClipSurface {
    ClipSurfaceMethods *lpVtbl;
};
struct ClipRect {
    long left, top, right, bottom;
};

struct ClipGlyphImage {
    ClipSurface *surface;    // +0x00
    int width;               // +0x04
    int height;              // +0x08
};
struct ClipGlyph {
    ClipGlyphImage *image;   // +0x00
    int picture;             // +0x04
    int kind;                // +0x08
};
struct ClipFont {
    char pad00[0x64];
    int count;               // +0x64
    ClipGlyph *glyphs;       // +0x68
};
struct ClipPicture {
    void *data;              // +0x00
    ClipSurface *surface;    // +0x04
    int width;               // +0x08
    int height;              // +0x0c
    int f10, f14, kind, f1c;
};
extern ClipFont *current_font;
extern ClipPicture *track_data;
extern int f_4a0268;
extern ClipSurface *back_buffer;
extern ClipSurface *front_buffer;
extern ClipSurface *third_surface;
// FUNCTION: MENU 0x40df60
void restore_surface(ClipSurface *surface);

// FUNCTION: MENU 0x411ff0
void blit_region(int source, int dest, int left, int top, int right, int bottom, int f)
{
    ClipRect to, from;
    long result;
    unsigned long flags = 0x1000000;
    if (f & 8)
        flags |= 0x8000;
    if (right < 0 || left > display_width || bottom < 0 || top > display_height || source == dest)
        return;
    if (left < 0)
        left = 0;
    if (top < 0)
        top = 0;
    if (bottom > display_height)
        bottom = display_height;
    if (right > display_width)
        right = display_width;
    if (left >= right || top >= bottom)
        return;
    to.left = left;
    to.right = right;
    to.top = top;
    to.bottom = bottom;
    from.left = left;
    from.right = right;
    from.top = top;
    from.bottom = bottom;
    switch (dest) {
    case 0:
        restore_surface(back_buffer);
        if (source == 1) {
            restore_surface(front_buffer);
            result = back_buffer->lpVtbl->Blt(back_buffer, &to, front_buffer, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 165, dd_error(result));
        } else {
            restore_surface(third_surface);
            result = back_buffer->lpVtbl->Blt(back_buffer, &to, third_surface, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 174, dd_error(result));
        }
        break;
    case 1:
        restore_surface(front_buffer);
        if (source == 0) {
            restore_surface(back_buffer);
            result = front_buffer->lpVtbl->Blt(front_buffer, &to, back_buffer, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 190, dd_error(result));
        } else {
            restore_surface(third_surface);
            result = front_buffer->lpVtbl->Blt(front_buffer, &to, third_surface, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 200, dd_error(result));
        }
        break;
    case 2:
        restore_surface(third_surface);
        if (source == 0) {
            restore_surface(back_buffer);
            result = third_surface->lpVtbl->Blt(third_surface, &to, back_buffer, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 215, dd_error(result));
        } else {
            restore_surface(front_buffer);
            result = third_surface->lpVtbl->Blt(third_surface, &to, front_buffer, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 225, dd_error(result));
        }
        break;
    default:
        fatal_error(" %s(%d) : unidentified focus error (%d).\n", CLIPBLIT, 230, source);
        break;
    }
}

// FUNCTION: MENU 0x4122e0
void stretch_blit(int source, int dest, int left, int top, int right, int bottom, int to_left, int to_top, int to_right, int to_bottom, unsigned char f)
{
    ClipRect to, from;
    long result;
    unsigned long flags = 0x1000000;
    if (f & 8)
        flags |= 0x8000;
    if (right < 0 || left > display_width || bottom < 0 || top > display_height)
        return;
    if (left < 0)
        left = 0;
    if (top < 0)
        top = 0;
    if (bottom > display_height)
        bottom = display_height;
    if (right > display_width)
        right = display_width;
    if (left >= right || top >= bottom)
        return;
    to.left = to_left;
    to.right = to_right;
    to.top = to_top;
    to.bottom = to_bottom;
    from.left = left;
    from.right = right;
    from.top = top;
    from.bottom = bottom;
    switch (dest) {
    default:
        fatal_error(" %s(%d) : unidentified focus error (%d).\n", CLIPBLIT, 408, source);
        break;
    case 2:
        restore_surface(third_surface);
        switch (source) {
        case 2:
            result = third_surface->lpVtbl->Blt(third_surface, &to, third_surface, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 370, dd_error(result));
            break;
        case 1:
            restore_surface(front_buffer);
            result = third_surface->lpVtbl->Blt(third_surface, &to, front_buffer, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 364, dd_error(result));
            break;
        case 0:
            restore_surface(back_buffer);
            result = third_surface->lpVtbl->Blt(third_surface, &to, back_buffer, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 355, dd_error(result));
            break;
        }
        break;
    case 1:
        restore_surface(front_buffer);
        switch (source) {
        case 2:
            restore_surface(third_surface);
            result = front_buffer->lpVtbl->Blt(front_buffer, &to, third_surface, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 402, dd_error(result));
            break;
        case 1:
            result = front_buffer->lpVtbl->Blt(front_buffer, &to, front_buffer, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 393, dd_error(result));
            break;
        case 0:
            restore_surface(back_buffer);
            result = front_buffer->lpVtbl->Blt(front_buffer, &to, back_buffer, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 387, dd_error(result));
            break;
        }
        break;
    case 0:
        restore_surface(back_buffer);
        switch (source) {
        case 2:
            restore_surface(third_surface);
            result = back_buffer->lpVtbl->Blt(back_buffer, &to, third_surface, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 338, dd_error(result));
            break;
        case 1:
            restore_surface(front_buffer);
            result = back_buffer->lpVtbl->Blt(back_buffer, &to, front_buffer, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 329, dd_error(result));
            break;
        case 0:
            result = back_buffer->lpVtbl->Blt(back_buffer, &to, back_buffer, &from, flags, 0);
            if (result)
                fatal_error(" %s(%d) : blitting error (%s).", CLIPBLIT, 320, dd_error(result));
            break;
        }
        break;
    }
}

extern int track_count;
extern int back_pitch;
extern int front_pitch;
extern int third_pitch;
void *lock_surface(ClipSurface *surface);
// FUNCTION: MENU 0x40df10
void unlock_surface(ClipSurface *surface, void *data);
void sequence_none(void *screen, void *data, int x, int y, int w, int h, int skip, int pitch);

// FUNCTION: MENU 0x4126a0
void clip_blit(int focus, int index, int x, int y, int mode)
{
    ClipRect from, to;
    int w, h, u, v, pitch, skip;
    long result;
    void *screen;
    char *data;
    unsigned long flags = 0x1008000;
    if (index < 0 || index > track_count)
        fatal_error(" %s(%d) : illegal array index %d\n", CLIPBLIT, 690, index);
    if (!track_data[index].f1c)
        fatal_error(" %s(%d) : blt with unallocated mem image %d\n", CLIPBLIT, 693, index);
    if (track_data[index].kind == 4) {
        switch (focus) {
        default:
            fatal_error(" %s(%d) : unidentified focus error (%d).\n", CLIPBLIT, 712, focus);
            break;
        case 2:
            screen = lock_surface(third_surface);
            pitch = third_pitch;
            break;
        case 1:
            screen = lock_surface(front_buffer);
            pitch = front_pitch;
            break;
        case 0:
            screen = lock_surface(back_buffer);
            pitch = back_pitch;
            break;
        }
        w = track_data[index].width;
        h = track_data[index].height;
        if (!(mode & 2)) {
            x -= track_data[index].f10;
            y -= track_data[index].f14;
        }
        data = (char *)track_data[index].data;
        if (mode & 1) {
            skip = 0;
            if (!clip_set)
                fatal_error(" %s(%d) : no clipping limit set\n", CLIPBLIT, 733);
            if (x + w < clip_left || x > clip_right || y + h < clip_top || y > clip_bottom)
                return;
            if (y < clip_top) {
                data += (clip_top - y) * w;
                h -= clip_top - y;
                y = clip_top;
                if (h <= 0)
                    return;
            }
            if (y + h > clip_bottom) {
                h = clip_bottom - y;
                if (h <= 0)
                    return;
            }
            if (x < clip_left) {
                skip = clip_left - x;
                data += skip;
                w -= skip;
                x = clip_left;
                if (w <= 0)
                    return;
            }
            if (x + w > clip_right) {
                skip = w - clip_right + x;
                w = clip_right - x;
                if (w <= 0)
                    return;
            }
            sequence_none(screen, data, x, y, w, h, skip, pitch);
        } else
            sequence_none(screen, data, x, y, w, h, 0, pitch);
        switch (focus) {
        default:
            fatal_error(" %s(%d) : unidentified focus error (%d).\n", CLIPBLIT, 841, focus);
            break;
        case 2:
            unlock_surface(third_surface, screen);
            break;
        case 1:
            unlock_surface(front_buffer, screen);
            break;
        case 0:
            unlock_surface(back_buffer, screen);
            break;
        }
        return;
    }
    u = 0;
    v = 0;
    if (mode & 4)
        flags = 0x1000000;
    w = track_data[index].width;
    h = track_data[index].height;
    if (!(mode & 2)) {
        x -= track_data[index].f10;
        y -= track_data[index].f14;
    }
    if (!clip_set)
        fatal_error(" %s(%d) : no clipping limit set\n", CLIPBLIT, 866);
    if (x + w < clip_left || x > clip_right || y + h < clip_top || y > clip_bottom)
        return;
    if (y < clip_top) {
        v = clip_top - y;
        y = clip_top;
        h -= v;
        if (h <= 0)
            return;
    }
    if (y + h > clip_bottom) {
        h = clip_bottom - y;
        if (h <= 0)
            return;
    }
    if (x < clip_left) {
        u = clip_left - x;
        x = clip_left;
        w -= u;
        if (w <= 0)
            return;
    }
    if (x + w > clip_right) {
        w = clip_right - x;
        if (w <= 0)
            return;
    }
    to.left = x;
    to.right = x + w;
    to.top = y;
    to.bottom = y + h;
    from.left = u;
    from.right = u + w;
    from.top = v;
    from.bottom = v + h;
    if (track_data[index].surface->lpVtbl->IsLost(track_data[index].surface)) {
        trace(" %s(%d) : had to restore %d\n", CLIPBLIT, 925, index);
        track_data[index].surface->lpVtbl->Restore(track_data[index].surface);
    }
    switch (focus) {
    case 2:
        restore_surface(third_surface);
        result = third_surface->lpVtbl->Blt(third_surface, &to, track_data[index].surface, &from, flags, 0);
        if (result)
            fatal_error(" %s(%d) : set mem image (%d) to buffer screen blitting error (%d,%d) , (%d,%d) , (%d,%d) (%d,%d) (%s).", CLIPBLIT, 952, index, x, y, w, h, u, v, track_data[index].width, track_data[index].height, dd_error(result));
        break;
    case 1:
        restore_surface(front_buffer);
        result = front_buffer->lpVtbl->Blt(front_buffer, &to, track_data[index].surface, &from, flags, 0);
        if (result)
            fatal_error(" %s(%d) : set mem image (%d) to back screen blitting error (%d,%d) , (%d,%d) , (%d,%d) (%d,%d) (%s).", CLIPBLIT, 944, index, x, y, w, h, u, v, track_data[index].width, track_data[index].height, dd_error(result));
        break;
    case 0:
        restore_surface(back_buffer);
        result = back_buffer->lpVtbl->Blt(back_buffer, &to, track_data[index].surface, &from, flags, 0);
        if (result)
            fatal_error(" %s(%d) : set mem image (%d) to screen blitting error (%d,%d) , (%d,%d) , (%d,%d) (%d,%d) (%s).", CLIPBLIT, 936, index, x, y, w, h, u, v, track_data[index].width, track_data[index].height, dd_error(result));
        break;
    }
}

// FUNCTION: MENU 0x412cd0
void draw_glyph(int focus, int c, int x, int y)
{
    ClipRect from, to;
    int w, h, u, v;
    long result;
    u = 0;
    v = 0;
    if (c < 0 || c >= current_font->count)
        fatal_error(" %s(%d) : illegal character index %d (max=%d)\n" CLIPBLIT, 1115, c, current_font->count);
    ClipFont *font = current_font;
    switch (current_font->glyphs[c].kind) {
    case 0:
        break;
    case 1:
        w = font->glyphs[c].image->width;
        h = font->glyphs[c].image->height;
        if (!clip_set)
            fatal_error(" %s(%d) : no clipping limit set\n", CLIPBLIT, 1134);
        if (x + w < clip_left || x > clip_right || y + h < clip_top || y > clip_bottom)
            return;
        if (y < clip_top) {
            v = clip_top - y;
            y = clip_top;
            h -= v;
            if (h <= 0)
                return;
        }
        if (y + h > clip_bottom) {
            h = clip_bottom - y;
            if (h <= 0)
                return;
        }
        if (x < clip_left) {
            u = clip_left - x;
            x = clip_left;
            w -= u;
            if (w <= 0)
                return;
        }
        if (x + w > clip_right) {
            w = clip_right - x;
            if (w <= 0)
                return;
        }
        if (f_4a0268)
            x = x / 2 * 2;
        to.left = x;
        to.right = x + w;
        to.top = y;
        to.bottom = y + h;
        from.left = u;
        from.right = u + w;
        from.top = v;
        from.bottom = v + h;
        if (current_font->glyphs[c].image->surface->lpVtbl->IsLost(current_font->glyphs[c].image->surface)) {
            trace(" %s(%d) : had to restore %d\n", CLIPBLIT, 1197, c);
            current_font->glyphs[c].image->surface->lpVtbl->Restore(current_font->glyphs[c].image->surface);
        }
        switch (focus) {
        case 2:
            restore_surface(third_surface);
            result = third_surface->lpVtbl->Blt(third_surface, &to, current_font->glyphs[c].image->surface, &from, 0x1008000, 0);
            if (result)
                fatal_error(" %s(%d) : set mem image (%d) to buffer screen blitting error (%d,%d) , (%d,%d) , (%d,%d) (%d,%d) (%s).", CLIPBLIT, 1223, c, x, y, w, h, u, v, track_data[c].width, track_data[c].height, dd_error(result));
            break;
        case 1:
            restore_surface(front_buffer);
            result = front_buffer->lpVtbl->Blt(front_buffer, &to, current_font->glyphs[c].image->surface, &from, 0x1008000, 0);
            if (result)
                fatal_error(" %s(%d) : set mem image (%d) to back screen blitting error (%d,%d) , (%d,%d) , (%d,%d) (%d,%d) (%s).", CLIPBLIT, 1215, c, x, y, w, h, u, v, track_data[c].width, track_data[c].height, dd_error(result));
            break;
        case 0:
            restore_surface(back_buffer);
            result = back_buffer->lpVtbl->Blt(back_buffer, &to, current_font->glyphs[c].image->surface, &from, 0x1008000, 0);
            if (result)
                fatal_error(" %s(%d) : set mem image (%d) to screen blitting error (%d,%d) , (%d,%d) , (%d,%d) (%d,%d) (%s).", CLIPBLIT, 1207, c, x, y, w, h, u, v, track_data[c].width, track_data[c].height, dd_error(result));
            break;
        }
        break;
    }
}
