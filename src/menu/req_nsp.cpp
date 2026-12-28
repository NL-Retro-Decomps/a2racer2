// req_nsp.cpp: new-player name input requester.
#include <string.h>

#pragma auto_inline(off)

// FUNCTION: MENU 0x40d4b0
void trace(const char *fmt, ...);
// FUNCTION: MENU 0x406920
void wait_esc_up();
// FUNCTION: MENU 0x406950
void wait_enter_up();
// FUNCTION: MENU 0x40ecf0
void set_font(void *font);
// FUNCTION: MENU 0x40f4f0
void set_font_color(int color);
// FUNCTION: MENU 0x40f520
void set_font_color2(int color);
// FUNCTION: MENU 0x411b00
void destroy_form();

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
void nsp_req_open_screen(void *param);
void free_sound_buffer(int *buf);

extern char font_midfont[];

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
int run_nsp_req(char *out, int max_len, void *param)
{
    int running = 1;
    int cancelled = 0;
    int sfx = -1;
    nsp_req_open_screen(param);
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
