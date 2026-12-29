// special_anim.cpp: menu screen animation and bar-drawing helpers.
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#pragma auto_inline(off)

// FUNCTION: MENU 0x40b0f0
int check_slot(const char *file, int line, int slot);

// FUNCTION: MENU 0x40d4b0
void trace(const char *fmt, ...);
// FUNCTION: MENU 0x40d650
void fatal_error(const char *fmt, ...);
// FUNCTION: MENU 0x40d6f0
void flip();
// FUNCTION: MENU 0x40ecf0
void set_font(void *font);
// FUNCTION: MENU 0x40f670
int print_text(int surface, int x, int y, const char *fmt, ...);
// FUNCTION: MENU 0x410830
void redraw_mouse(int focus);
// FUNCTION: MENU 0x4108c0
void show_mouse(int focus);
// FUNCTION: MENU 0x40a150
void set_sound_buffer_volume(int buf, int vol);
// FUNCTION: MENU 0x40a170
void play_sfx_buffer(int *buf, const char *name);
// FUNCTION: MENU 0x40ecb0
int get_font_color();
// FUNCTION: MENU 0x40ecf0
void set_font(void *font);
// FUNCTION: MENU 0x40f4f0
void set_font_color(int color);
// FUNCTION: MENU 0x40f520
void set_font_color2(int color);
// FUNCTION: MENU 0x40f550
void set_font_color3(int color);
// FUNCTION: MENU 0x410060
void mouse_hide();
// FUNCTION: MENU 0x4100c0
void mouse_show();
// FUNCTION: MENU 0x4102e0
void get_mouse_pos(int *x, int *y, int *btn);

#pragma pack(push, 1)
struct SliderDef {
    int width;
    int height;
    char pad08[9];
};
#pragma pack(pop)
struct SliderCtrl {
    int x;
    int y;
    int f[5];
};
// FUNCTION: MENU 0x40b880
void draw_slider(int focus, SliderDef def, SliderCtrl ctrl, int pct);
void stretch_blit(int dst, int src, int sx0, int sy0, int sx1, int sy1, int dx0, int dy0, int dx1, int dy1, int flags);

extern char font_cyber[];
extern char font_stdfont[];
extern int anim_text_sfx;

void blit_screen_rect(int dst, int src, int x, int y, int w, int h, int flags);
int get_anim_image(const char *file, int line, int anim, int frame);
void clip_blit_centered(int focus, int img, int x, int y, int flags);
void step_animated_button(void *btn, int index);
void draw_bar(int focus, int x, int y, int index, int val);

extern int display_width;
extern int display_height;

struct Sprite {
    void *data;
    void *surface;
    int width;
    int height;
    int f10, f14, f18, f1c;
};
extern Sprite *track_data;

struct Rect {
    long left, top, right, bottom;
};

// FUNCTION: MENU 0x40bae0
void copy_screen_to_front()
{
    blit_screen_rect(0, 1, 0, 0, display_width, display_height, 0);
    redraw_mouse(1);
}

// FUNCTION: MENU 0x40bb10
void show_mouse_and_flip()
{
    show_mouse(1);
    flip();
}

// FUNCTION: MENU 0x40bb20
int point_in_rect(int x, int y, int w, int h, int px, int py)
{
    if (px >= x && px <= x + w && py >= y && py <= y + h)
        return 1;
    return 0;
}

// FUNCTION: MENU 0x40bb60
void get_anim_size(int anim, int *w, int *h)
{
    int img = get_anim_image(__FILE__, 240, anim, 0);
    *w = track_data[img].width;
    *h = track_data[img].height;
}

// FUNCTION: MENU 0x40bba0
int clip_rect_to_screen(Rect *r)
{
    if (r->right < 0 || r->left >= display_width || r->bottom < 0 || r->top >= display_height)
        return 0;
    if (r->left < 0)
        r->left = 0;
    if (r->top < 0)
        r->top = 0;
    if (r->right >= display_width - 1)
        r->right = display_width - 1;
    if (r->bottom >= display_height - 1)
        r->bottom = display_height - 1;
    return 1;
}

extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();

struct AnimFrame {
    int f00;
    int index;
};
struct Anim {
    int count;
    int f04;
    AnimFrame *frames;
};
extern Anim *anims;

struct AnimObj {
    int frame;               // +0x00
    int x;                   // +0x04
    int y;                   // +0x08
    int width;               // +0x0c
    int height;              // +0x10
    int frame_count;         // +0x14
    int anim_id;             // +0x18
    unsigned long last_time; // +0x1c
    int delay;               // +0x20
};

// FUNCTION: MENU 0x40bc10
void set_anim_obj_f20(AnimObj *obj, int val)
{
    obj->delay = val;
}

// FUNCTION: MENU 0x40bd00
void init_anim_data(int x, int y, int delay, AnimObj *obj, int anim_id)
{
    trace("Entry init_anim_data\n");
    obj->frame_count = anims[delay].count;
    int img = get_anim_image(__FILE__, 378, anim_id, 0);
    obj->width = track_data[img].width;
    obj->height = track_data[img].height;
    obj->x = x;
    obj->y = y;
    obj->frame = 0;
    obj->anim_id = anim_id;
    obj->last_time = timeGetTime();
    obj->delay = delay;
}

#pragma pack(push, 1)
struct AnimButton {
    char pad00[0x68];
    int done;                // +0x68
    char pad6c[0x8a - 0x6c];
};
struct AnimButtons {
    int count;               // +0x00
    int all_done;            // +0x04
    AnimButton buttons[1];   // +0x08
};
#pragma pack(pop)

struct AnimHeader {
    int frame;               // +0x00
    int ys[10];              // +0x04..0x28
    unsigned long last_time; // +0x2c
    int done;                // +0x30
    int f34;                 // +0x34
    int header_frame;        // +0x38
};

void create_sine_table(int *table, int count, int max_val);

// FUNCTION: MENU 0x40c320
void init_animated_header(AnimHeader *h, int frame)
{
    trace("Entry init_animated_header\n");
    int count = anims[3].count;
    if (frame < 0 || frame >= count)
        fatal_error("%s (%d) Incorrect header frame:%d", __FILE__, 758, frame);
    h->header_frame = frame;
    int img = get_anim_image(__FILE__, 765, 3, frame);
    int hgt = track_data[img].height;
    h->frame = 0;
    create_sine_table(h->ys, 10, hgt);
    h->done = 0;
    h->last_time = 0;
}

// FUNCTION: MENU 0x40c3b0
void next_animated_header_frame(AnimHeader *h)
{
    trace("Entry next_animated_header_frame\n");
    if (!h->done) {
        if (timeGetTime() - h->last_time >= 20) {
            h->last_time = timeGetTime();
            int img = get_anim_image(__FILE__, 812, 3, h->header_frame);
            clip_blit_centered(1, img, 0, h->ys[h->frame] - track_data[img].height, 3);
            h->frame++;
        }
        if (h->frame >= 10)
            h->done = 1;
    }
}

// FUNCTION: MENU 0x40c430
void init_animated_buttons(AnimButtons *ab)
{
    int snd = -1;
    trace("Entry init_animated_buttons\n");
    ab->count = 0;
    ab->all_done = 0;
    play_sfx_buffer(&snd, "slide.wav");
}

// FUNCTION: MENU 0x40c890
void handle_animated_buttons(AnimButtons *ab)
{
    int done_count = 0;
    trace("Entry handle_animated_buttons\n");
    if (!ab->all_done) {
        for (int i = 0; i < ab->count; i++) {
            step_animated_button(&ab->buttons[i], i);
            if (ab->buttons[i].done)
                done_count++;
        }
        if (done_count == ab->count)
            ab->all_done = 1;
    }
}

// FUNCTION: MENU 0x40c8f0
void draw_bar_panel(int focus, int x, int y, int anim, int *vals, int count)
{
    int img = get_anim_image(__FILE__, 1108, anim, 0);
    clip_blit_centered(focus, img, x, y, 2);
    for (int i = 0; i < count; i++)
        draw_bar(focus, x, y, i, vals[i]);
}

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

// FUNCTION: MENU 0x40cfc0
void print_centered_text(int focus, Rect r, void *font, const char *text)
{
    trace("Entry print_centered_text\n");
    set_font(font);
    int w = strlen(text) * current_font->glyphs['a'].image->width;
    int h = current_font->glyphs['a'].image->height;
    int y = r.top + (r.bottom - h - r.top + 1) / 2;
    int x = r.left + (r.right - w - r.left + 1) / 2;
    print_text(focus, x, y, text);
}

// FUNCTION: MENU 0x40d040
void get_centered_text(Rect r, Rect *out, void *font, const char *text)
{
    trace("Entry get_centered_text\n");
    set_font(font);
    int w = strlen(text) * current_font->glyphs['a'].image->width;
    int h = current_font->glyphs['a'].image->height;
    int rw = r.right - r.left + 1;
    int rh = r.bottom - r.top + 1;
    out->left = r.left + (rw - w) / 2;
    out->top = r.top + (rh - h) / 2;
    out->right = r.left + (rw + w) / 2;
    out->bottom = r.top + (rh + h) / 2;
}

extern int active_slot;

#pragma pack(push, 1)
struct SaveSlot {
    char pad00[0x12];
    int car;                 // +0x12 (0x43ec3a - 0x43ec28)
    char pad16[0x0d];
    int upgrades[6];         // +0x23 (0x43ec4b - 0x43ec28)
    char pad3b[0x218 - 0x3b];
};
#pragma pack(pop)
// GLOBAL: MENU 0x43ec28
extern SaveSlot save_slots[];

struct CarBaseStats {
    int stats[12];           // 0x30 bytes
};
extern CarBaseStats car_base_stats[];

struct GarageItem {
    char pad00[0x68];
    int deltas[4];           // +0x68 (0x42b920 - 0x42b8b8), total 0x78 bytes
};
extern GarageItem garage_items[6];

// FUNCTION: MENU 0x40b880
void draw_slider(int focus, SliderDef def, SliderCtrl ctrl, int pct)
{
    if (pct < 1 || pct > 100)
        fatal_error("%s (%d) Percent slider=%d", __FILE__, 50, pct);
    mouse_hide();
    int knob_img = get_anim_image(__FILE__, 56, 41, 0);
    int bg_img = get_anim_image(__FILE__, 59, 43, 0);
    clip_blit_centered(focus, bg_img, ctrl.x, ctrl.y, 2);
    int knob_w = track_data[knob_img].width;
    int bg_w = track_data[bg_img].width;
    int knob_x = ctrl.x + ((def.width - knob_w - 16) * pct) / 100 + 8;
    if (knob_x <= ctrl.x)
        knob_x = ctrl.x + 1;
    if (knob_x - ctrl.x > bg_w)
        knob_x = bg_w + ctrl.x;
    int fill_img = get_anim_image(__FILE__, 88, 42, 0);
    clip_blit_centered(2, fill_img, 0, 0, 2);
    stretch_blit(2, focus, 0, 0, track_data[fill_img].width, track_data[fill_img].height, ctrl.x + 8, ctrl.y + 5, knob_x, ctrl.y + def.height - 5, 0);
    clip_blit_centered(focus, knob_img, knob_x, ctrl.y + 2, 2);
    mouse_show();
}

// FUNCTION: MENU 0x40b9c0
int handle_slider_drag(SliderCtrl ctrl, SliderDef def, int *sound_buf)
{
    int old_val = 0;
    int btn = 1;
    int knob_w = track_data[get_anim_image(__FILE__, 124, 41, 0)].width;
    int mx, my, val;
    while (1) {
        if (!(btn & 3))
            break;
        get_mouse_pos(&mx, &my, &btn);
        val = (int)((100.0 / (def.width - knob_w)) * (mx - ctrl.x));
        if (val < 1)
            val = 1;
        if (val > 100)
            val = 100;
        if (old_val != val) {
            copy_screen_to_front();
            draw_slider(1, def, ctrl, val);
            show_mouse_and_flip();
            old_val = val;
            set_sound_buffer_volume(*sound_buf, val);
        }
    }
    return val;
}

struct SpecialAnim {
    int frame;               // +0x00
    int x;                   // +0x04
    int y;                   // +0x08
    int xlen;                // +0x0c
    int ylen;                // +0x10
    int count;               // +0x14
    int bg_anim;             // +0x18
    int last_time;           // +0x1c
    int fg_anim;             // +0x20
};

// FUNCTION: MENU 0x40bc20
void handle_special_animation(SpecialAnim *a)
{
    trace("Entry handle_special_animation\n");
    int y = a->y;
    int x = a->x;
    int midx = x + a->xlen / 2;
    int midy = y + a->ylen / 2;
    trace("X:%d  Y:%d  XLEN:%d  YLEN:%d  MIDX:%d  MIDY:%d\n", x, y, a->xlen, a->ylen, midx, midy);
    int now = timeGetTime();
    if (now - a->last_time > 33) {
        int bg = get_anim_image(__FILE__, 339, a->bg_anim, 0);
        clip_blit_centered(1, bg, x, y, 2);
        a->frame++;
        if (a->frame >= a->count)
            a->frame = 0;
        int fg = get_anim_image(__FILE__, 349, a->fg_anim, a->frame);
        clip_blit_centered(1, fg, midx, midy, 0);
        a->last_time = now;
    }
}

// FUNCTION: MENU 0x40c020
void draw_gradient_text(const char *str, int x, int y, int len, int c1, int c2)
{
    if ((int)strlen(str) < len)
        fatal_error("%s (%d) Incorrect string size", __FILE__, 554);
    int diff;
    if (c2 > c1)
        diff = c2 - c1;
    else
        diff = c1 - c2;
    int char_w = current_font->glyphs['a'].image->width;
    set_font_color(c1);
    set_font_color2(255);
    set_font_color3(0);
    int start = len - diff;
    for (int i = 0; i < len; i++) {
        if (i >= start) {
            if (c2 > c1)
                set_font_color(c1 + (i - start) + 1);
            else
                set_font_color(c1 - (i - start) - 1);
        }
        print_text(1, x + i * char_w, y, "%c", (unsigned char)str[i]);
    }
}

struct AnimText {
    int x;                   // +0x00
    int y;                   // +0x04
    int char_w;              // +0x08
    int char_h;              // +0x0c
    int f10;                 // +0x10
    int f14;                 // +0x14
    int f18;                 // +0x18
    int f1c;                 // +0x1c
    int f20;                 // +0x20
    char text[256];          // +0x24
    int f124;                // +0x124
};

// FUNCTION: MENU 0x40c110
void next_animated_text_frame(AnimText *at)
{
    trace("Entry next_animated_text_frame\n");
    if (at->f124)
        return;
    int diff;
    int len = strlen(at->text);
    if (at->f18 > at->f14)
        diff = at->f18 - at->f14;
    else
        diff = at->f14 - at->f18;
    if (diff < 0)
        fatal_error("%s (%d) Error in animated text\nend_pal(%d) start_pal(%d)", __FILE__, 640, at->f14, at->f18);
    if (timeGetTime() - at->f20 > 33) {
        at->f20 = timeGetTime();
        set_font(font_stdfont);
        int old_color = get_font_color();
        if (at->f1c <= len) {
            if (at->text[at->f1c] != ' ')
                play_sfx_buffer(&anim_text_sfx, "print.wav");
            draw_gradient_text(at->text, at->x, at->y, at->f1c, at->f14, at->f18);
        } else {
            if (at->f18 > at->f14)
                draw_gradient_text(at->text, at->x, at->y, strlen(at->text), at->f14, len - at->f1c + at->f18 - 1);
            else
                draw_gradient_text(at->text, at->x, at->y, strlen(at->text), at->f14, at->f1c - len + at->f18 - 1);
        }
        set_font_color(old_color);
        at->f1c++;
    }
    len += diff;
    if (at->f1c >= len)
        at->f124 = 1;
}

// FUNCTION: MENU 0x40c250
void init_anim_text(const char *str, int x, int y, int f14, int f18, AnimText *at)
{
    trace("Entry init_anim_text\n");
    at->x = x;
    at->y = y;
    at->f14 = f14;
    at->f18 = f18;
    at->f1c = 0;
    at->f20 = 0;
    if (strlen(at->text) > 256)
        fatal_error("%s (%d) String too large for animated text!", __FILE__, 721);
    strcpy(at->text, str);
    set_font(font_cyber);
    at->char_w = current_font->glyphs['a'].image->width;
    at->char_h = current_font->glyphs['a'].image->height;
    at->f124 = 0;
}

// FUNCTION: MENU 0x40bd90
void create_sine_table(int *table, int count, int max_val)
{
    double a;
    int i = 0;
    trace("Entry create_sine_table\n");
    double step = 1.57 / count;
    a = 0.0;
    double max_d = max_val;
    while (a < 1.57) {
        if (i >= count)
            fatal_error("%s (%d) Not enough memory allocated for sine table!", __FILE__, 427);
        table[i] = (int)(sin(a) * max_d);
        i++;
        double next = step + a;
        a = next;
    }
    table[i - 1] = max_val;
}

// FUNCTION: MENU 0x40e2b0
void fill_rect(int surface, int x0, int y0, int x1, int y1, int color);

// FUNCTION: MENU 0x40be30
void scroll_special_animation(int anim1, int anim2, AnimObj *a, int dir)
{
    int sine[20];
    unsigned long last_time = 0;
    trace("Entry scroll_special_animation\n");
    int x1 = a->x;
    int y1 = a->y;
    int w = a->width;
    int h = a->height;
    int x2 = x1 + w;
    int y2 = y1 + h;
    int cx = w / 2;
    int cy = h / 2;
    create_sine_table(sine, 20, w);
    int bg = get_anim_image(__FILE__, 473, a->anim_id, 0);
    int step = 0;
    while (step != 20) {
        if (timeGetTime() - last_time > 33) {
            last_time = timeGetTime();
            clip_blit_centered(2, bg, 0, h, 2);
            fill_rect(2, 0, 0, a->width * 2, a->height, 255);
            int img1 = get_anim_image(__FILE__, 493, anim1, a->frame);
            clip_blit_centered(2, img1, cx, cy, 4);
            int img2 = get_anim_image(__FILE__, 496, anim2, a->frame);
            clip_blit_centered(2, img2, cx + a->width, cy, 4);
            a->frame++;
            if (a->frame >= a->frame_count - 1)
                a->frame = 0;
            int sx;
            if (dir)
                sx = sine[step];
            else
                sx = a->width - sine[step];
            stretch_blit(2, 2, sx, 0, sx + a->width, h, 0, h, w, h * 2, 8);
            stretch_blit(2, 0, 0, h, w, h * 2, x1, y1, x2, y2, 0);
            step++;
        }
    }
}

#pragma pack(push, 1)
struct AnimBtnEntry {
    int x0;                  // +0x00 (+0x08 in AnimBtnSet)
    int y0;                  // +0x04 (+0x0c)
    int x1;                  // +0x08 (+0x10)
    int y1;                  // +0x0c (+0x14)
    int w;                   // +0x10 (+0x18)
    int h;                   // +0x14 (+0x1c)
    int anim;                // +0x18 (+0x20)
    int f1c;                 // +0x1c (+0x24)
    int sin_x[8];            // +0x20 (+0x28)
    int sin_y[8];            // +0x40 (+0x48)
    int f60;                 // +0x60 (+0x68)
    int delay;               // +0x64 (+0x6c)
    int f68;                 // +0x68 (+0x70)
    char text[30];           // +0x6c (+0x74), total 0x8a bytes
};
struct AnimBtnSet {
    int count;               // +0x00
    int f04;                 // +0x04
    AnimBtnEntry btns[11];   // +0x08
};
#pragma pack(pop)

// FUNCTION: MENU 0x40c470
void add_animated_button(AnimBtnSet *ab, int anim, int x0, int y0, int x1, int y1, int delay, const char *text)
{
    trace("Entry add_animated_button\n");
    if (ab->count < 0 || ab->count > 10)
        fatal_error("%s(%d) Incorrect index nr of buttons :%d", __FILE__, 876, ab->count);
    ab->btns[ab->count].x0 = x0;
    ab->btns[ab->count].y0 = y0;
    ab->btns[ab->count].x1 = x1;
    ab->btns[ab->count].y1 = y1;
    int img = get_anim_image(__FILE__, 886, anim, 0);
    ab->btns[ab->count].w = track_data[img].width;
    ab->btns[ab->count].h = track_data[img].height;
    ab->btns[ab->count].f60 = 0;
    ab->btns[ab->count].f1c = 0;
    ab->btns[ab->count].f68 = 0;
    ab->btns[ab->count].delay = delay;
    ab->btns[ab->count].anim = anim;
    if (strlen(text) > 30)
        fatal_error("%s (%d) String too large for animated button!", __FILE__, 906);
    strcpy(ab->btns[ab->count].text, text);
    create_sine_table(ab->btns[ab->count].sin_x, 8, x1 - x0);
    create_sine_table(ab->btns[ab->count].sin_y, 8, y1 - y0);
    ab->count++;
}

extern char font_butfnt[];

// FUNCTION: MENU 0x40c660
void show_button_frame(AnimBtnEntry *b, int idx)
{
    Rect r, r2, orig_r;
    trace("Entry show_button_frame\n");
    if (b->f68)
        return;
    if (timeGetTime() - b->f60 < 33)
        return;
    b->f60 = timeGetTime();
    if (b->delay) {
        b->delay--;
        return;
    }
    int cur_x = b->x0 + b->sin_x[b->f1c];
    int cur_y = b->y0 + b->sin_y[b->f1c];
    int buf_y = idx * b->h;
    if (b->f1c) {
        int prev_x = b->x0 + b->sin_x[b->f1c - 1];
        int prev_y = b->y0 + b->sin_y[b->f1c - 1];
        r.left = prev_x;
        r.top = prev_y;
        r.right = prev_x + b->w - 1;
        r.bottom = prev_y + b->h - 1;
        if (clip_rect_to_screen(&r)) {
            int sx = r.left - prev_x;
            int sy = r.top - prev_y + buf_y;
            stretch_blit(2, 1, sx, sy, sx + (r.right - r.left), sy + (r.bottom - r.top),
                         r.left, r.top, r.right, r.bottom, 0);
        }
    }
    orig_r.left = r2.left = cur_x;
    orig_r.top = r2.top = cur_y;
    orig_r.right = r2.right = cur_x + b->w - 1;
    orig_r.bottom = r2.bottom = cur_y + b->h - 1;
    if (clip_rect_to_screen(&r2)) {
        int sx = r2.left - cur_x;
        int sy = r2.top - cur_y + buf_y;
        stretch_blit(1, 2, r2.left, r2.top, r2.right, r2.bottom,
                     sx, sy, sx + (r2.right - r2.left), sy + (r2.bottom - r2.top), 0);
    }
    int img = get_anim_image(__FILE__, 1032, b->anim, 0);
    clip_blit_centered(1, img, cur_x, cur_y, 3);
    trace("RECT=%d, %d, %d, %d, src_x:%d, src_y:%d\n",
          orig_r.left, orig_r.top, orig_r.right, orig_r.bottom, b->x0, b->y0);
    print_centered_text(1, orig_r, font_butfnt, b->text);
    b->f1c++;
    if (b->f1c >= 8)
        b->f68 = 1;
}

// FUNCTION: MENU 0x40c960
void draw_bar(int focus, int x, int y, int bar, int pct)
{
    Rect bars[4] = {
        { x + 11, y + 24 },
        { x + 11, y + 59 },
        { x + 11, y + 94 },
        { x + 11, y + 129 }
    };
    const char *labels[4] = { "Snelheid", "Acceleratie", "Remmen", "Wegligging" };
    float ranges[4][2] = { { 100.0f, 300.0f }, { 0.0f, 100.0f }, { 0.0f, 100.0f }, { 0.0f, 100.0f } };
    const char *units[4] = { "km/h", "%%", "%%", "%%" };
    char buf[64];
    trace("Entry show_car_property_bar\n");
    for (int i = 0; i < 4; i++) {
        bars[i].right = bars[i].left + 121;
        bars[i].bottom = bars[i].top + 18;
    }
    if (bar < 0 || bar > 3)
        fatal_error("%s(%d) Illegal bar number :%d", __FILE__, 1178, bar);
    if (pct < 1 || pct > 100)
        fatal_error("%s (%d) Percent slider=%d", __FILE__, 1184, pct);
    int img = get_anim_image(__FILE__, 1188, 53, bar);
    int w = track_data[img].width;
    int h = track_data[img].height;
    int fill_w = (bars[bar].right - bars[bar].left) * pct / 100;
    if (fill_w <= 0)
        fill_w = 1;
    if (fill_w > w)
        fill_w = w;
    int tmp_surf = (focus == 1) ? 2 : 1;
    clip_blit_centered(tmp_surf, img, 0, 0, 2);
    stretch_blit(tmp_surf, focus, 0, 0, fill_w, h,
                 bars[bar].left, bars[bar].top, bars[bar].left + fill_w, bars[bar].bottom, 0);
    set_font(font_stdfont);
    int old_color = get_font_color();
    set_font_color(47);
    print_text(focus, bars[bar].left + 5, bars[bar].top - 19, labels[bar]);
    double v = (ranges[bar][1] - ranges[bar][0]) * pct / 100.0f;
    sprintf(buf, "%3.0f", v + ranges[bar][0]);
    set_font_color(31);
    print_text(focus, bars[bar].right + 10, bars[bar].top - 2, buf);
    print_text(focus, bars[bar].right + 47, bars[bar].top - 2, units[bar]);
    set_font_color(old_color);
}

// FUNCTION: MENU 0x40cc80
void show_part_of_property_bar(int focus, int x, int y, int bar, int pct, int delta, int frame)
{
    Rect bars[4] = {
        { x + 11, y + 24 },
        { x + 11, y + 59 },
        { x + 11, y + 94 },
        { x + 11, y + 129 }
    };
    trace("Entry show_part_of_property_bar\n");
    for (int i = 0; i < 4; i++) {
        bars[i].right = bars[i].left + 121;
        bars[i].bottom = bars[i].top + 18;
    }
    if (bar < 0 || bar > 3)
        fatal_error("%s(%d) Illegal bar number :%d", __FILE__, 1285, bar);
    if (pct < 1 || pct > 100)
        fatal_error("%s (%d) Percent slider=%d", __FILE__, 1291, pct);
    int end_pct = pct + delta;
    if (end_pct > 100)
        end_pct = 100;
    if (end_pct < 1)
        end_pct = 1;
    int max_frames = anims[54].count;
    if (frame < 0 || frame >= max_frames)
        fatal_error("%s (%d) Illegal frame nr:%d!", __FILE__, 1311, frame);
    int img = get_anim_image(__FILE__, 1315, 54, frame);
    if (track_data[img].width != 121)
        fatal_error(" %s(%d) : error width != BAR_WIDTH (%d!=%d)", __FILE__, 1319, 121, track_data[img].width);
    if (track_data[img].height != 18)
        fatal_error(" %s(%d) : error width != BAR_WIDTH (%d!=%d)", __FILE__, 1322, 18, track_data[img].height);
    int img_w = track_data[img].width;
    int img_h = track_data[img].height;
    int x0 = (bars[bar].right - bars[bar].left) * pct / 100;
    int x1 = (bars[bar].right - bars[bar].left) * end_pct / 100;
    if (x0 < 0)
        x0 = 0;
    if (x0 >= img_w)
        x0 = img_w - 1;
    if (x1 > x0) {
        if (x1 < x0 + 4)
            x1 = x0 + 4;
        if (x1 < 0)
            x1 = 0;
        if (x1 >= img_w)
            x1 = img_w - 1;
        if (x1 >= x0 + 4) {
            int tmp = (focus == 1) ? 2 : 1;
            clip_blit_centered(tmp, img, 0, 0, 2);
            stretch_blit(tmp, focus, x0, 0, x1, img_h, bars[bar].left + x0, bars[bar].top, bars[bar].left + x1, bars[bar].bottom, 0);
        }
    }
}

// FUNCTION: MENU 0x40cef0
void calc_car_stats(int *out, int count)
{
    int car = save_slots[check_slot(__FILE__, 1401, active_slot)].car;
    for (int i = 0; i < count; i++)
        out[i] = car_base_stats[car].stats[i];
    for (int item = 0; item < 6; item++) {
        if (save_slots[check_slot(__FILE__, 1413, active_slot)].upgrades[item]) {
            for (int j = 0; j < count; j++) {
                if (garage_items[item].deltas[j]) {
                    out[j] += garage_items[item].deltas[j];
                    if (out[j] > 100)
                        out[j] = 100;
                    if (out[j] < 1)
                        out[j] = 1;
                }
            }
        }
    }
}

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
    do {
        switch (src[i]) {
        case '\0':
            if (started) {
                dst[i] = '\0';
                return i;
            }
            dst[i] = src[i];
            i++;
            break;
        case '\t':
        case '\n':
            if (started) {
                dst[i] = '\0';
                return i;
            }
            dst[i] = src[i];
            i++;
            break;
        case ' ':
            if (started) {
                dst[i] = '\0';
                return i;
            }
            dst[i] = src[i];
            i++;
            break;
        default:
            dst[i] = src[i];
            started = 1;
            i++;
            break;
        }
    } while (1);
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
