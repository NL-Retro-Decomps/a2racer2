// req_nsp.cpp: new-player name input requester.
#include <string.h>

#pragma auto_inline(off)

// FUNCTION: MENU 0x40d4b0
void trace(const char *fmt, ...);
// FUNCTION: MENU 0x40d6f0
void flip();
// FUNCTION: MENU 0x406920
void wait_esc_up();
// FUNCTION: MENU 0x406950
void wait_enter_up();
// FUNCTION: MENU 0x409c80
int m_af_image(const char *file, int line, int anim, int frame);
// FUNCTION: MENU 0x40ecf0
void set_font(void *font);
// FUNCTION: MENU 0x40f4f0
void set_font_color(int color);
// FUNCTION: MENU 0x40f520
void set_font_color2(int color);
// FUNCTION: MENU 0x410830
void redraw_mouse(int focus);
// FUNCTION: MENU 0x4108c0
void show_mouse(int focus);
// FUNCTION: MENU 0x411b00
void destroy_form();
// FUNCTION: MENU 0x411ba0
void create_form(void *form);

struct Rect {
    long left, top, right, bottom;
};
// FUNCTION: MENU 0x40cfc0
void print_centered_text(int focus, Rect r, void *font, const char *text);
void blit_screen_rect(int dst, int src, int x, int y, int w, int h, int flags);
void darken_screen(int focus);
void clip_blit_centered(int focus, int img, int x, int y, int flags);
void draw_wrapped_text(int focus, int x, int y, int width, const char *text);
void set_edit_colors(void *edit, int a, int b, int c, int d, int e, int f);
void wait_vblank_or_input();
void get_edit_text(int a, int b, char *buf, int len);

// FUNCTION: MENU 0x409d00
int handle_menu_input();
// FUNCTION: MENU 0x409de0
int prev_button(int count);
// FUNCTION: MENU 0x409e00
int next_button(int count);
// FUNCTION: MENU 0x40a170
void play_sfx_buffer(int *buf, const char *name);
// FUNCTION: MENU 0x4110f0
void focus_control(int idx);
// FUNCTION: MENU 0x40a280
void nsp_req_open_screen(const char *title);
void free_sound_buffer(int *buf);

extern char font_midfont[];
extern char font_stdfont[];
extern int display_width;
extern int display_height;
struct Control {
    int x, y;
    int type;
    void *data;
    int state;
    int old_state;
    void *window;
};
// GLOBAL: MENU 0x43ebb8
extern Control nsp_req_form[4];
extern char nsp_edit_ctrl[];

// FUNCTION: MENU 0x40a280
void nsp_req_open_screen(const char *title)
{
    trace("Entry nsp_req_open_screen\n");
    blit_screen_rect(0, 1, 0, 0, display_width, display_height, 0);
    redraw_mouse(1);
    blit_screen_rect(1, 2, 0, 0, display_width, display_height, 0);
    darken_screen(1);
    int bg = m_af_image(__FILE__, 71, 56, 0);
    clip_blit_centered(1, bg, display_width / 2, display_height / 2, 0);
    set_font(font_midfont);
    draw_wrapped_text(1, 170, 170, 330, "Vul je naam in en wordt lid van de A2 racing club");
    Rect r;
    r.left = (display_width - 401) / 2 + 10;
    r.top = (display_height - 222) / 2 + 8;
    r.right = (display_width - 401) / 2 + 390;
    r.bottom = (display_height - 222) / 2 + 33;
    print_centered_text(1, r, font_stdfont, title);
    show_mouse(1);
    flip();
    create_form(nsp_req_form);
    set_edit_colors(nsp_edit_ctrl, 63, 124, 63, 124, 63, 106);
}

// FUNCTION: MENU 0x40a3e0
void nsp_req_close_screen()
{
    trace("Entry nsp_req_close_screen\n");
    set_font(font_midfont);
    set_font_color(63);
    set_font_color2(255);
    wait_esc_up();
    wait_vblank_or_input();
    wait_enter_up();
    destroy_form();
}

// FUNCTION: MENU 0x40a430
int nsp_req_get_name(char *out, int max_len)
{
    char buf[8];
    get_edit_text(2, 0, buf, 8);
    if (strlen(buf) > 0)
        strncpy(out, buf, max_len);
    return strlen(buf) > 0;
}

// FUNCTION: MENU 0x40a490
int run_nsp_req(char *out, int max_len, const char *title)
{
    int running = 1;
    int cancelled = 0;
    int sfx = -1;
    nsp_req_open_screen(title);
    while (running) {
        switch (handle_menu_input()) {
        case 10005:
            focus_control(0);
        case 0:
            running = !nsp_req_get_name(out, max_len);
            break;
        case 10000:
            focus_control(1);
        case 1:
            cancelled = 1;
            running = 0;
            break;
        case 10002:
            play_sfx_buffer(&sfx, "click3.wav");
            focus_control(next_button(2));
            free_sound_buffer(&sfx);
            break;
        case 10001:
            play_sfx_buffer(&sfx, "click3.wav");
            focus_control(prev_button(2));
            free_sound_buffer(&sfx);
            break;
        }
    }
    nsp_req_close_screen();
    return cancelled;
}

extern char ok_btn_data[];
extern char cancel_btn_data[];
extern char edit_box_data[];
// SYNTHETIC: MENU 0x40a590
// $E2
// SYNTHETIC: MENU 0x40a5a0
// $E1
Control nsp_req_form[4] = {
    { (display_width - 401) / 2 + 24,  (display_height - 222) / 2 + 183, 1, ok_btn_data,     1 },
    { (display_width - 401) / 2 + 214, (display_height - 222) / 2 + 183, 1, cancel_btn_data, 3 },
    { 280, 255, 7, edit_box_data, 1 },
    { -1, -1, -1, 0, -1 },
};
