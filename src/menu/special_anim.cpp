// special_anim.cpp: menu screen animation and bar-drawing helpers.
#pragma auto_inline(off)

// FUNCTION: MENU 0x40d4b0
void trace(const char *fmt, ...);
// FUNCTION: MENU 0x40d6f0
void flip();
// FUNCTION: MENU 0x410830
void redraw_mouse(int focus);
// FUNCTION: MENU 0x4108c0
void show_mouse(int focus);
// FUNCTION: MENU 0x40a170
void play_sfx_buffer(int *buf, const char *name);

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

struct AnimObj {
    int f00[8];
    int f20;
};

// FUNCTION: MENU 0x40bc10
void set_anim_obj_f20(AnimObj *obj, int val)
{
    obj->f20 = val;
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
