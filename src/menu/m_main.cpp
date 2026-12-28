// m_main.cpp: main menu screen and music/input helpers.
#include <string.h>

#pragma auto_inline(off)

// FUNCTION: MENU 0x40d4b0
void trace(const char *fmt, ...);
// FUNCTION: MENU 0x40d650
void fatal_error(const char *fmt, ...);
// FUNCTION: MENU 0x40d6f0
void flip();
// FUNCTION: MENU 0x409c80
int m_af_image(const char *file, int line, int anim, int frame);
// FUNCTION: MENU 0x40a080
void play_lose_movie();
// FUNCTION: MENU 0x40a090
void play_win_movie();
// FUNCTION: MENU 0x40a0e0
void stop_sound_buffer(int *buf);
// FUNCTION: MENU 0x40a1c0
void play_music_buffer(int *buf, const char *name);
// FUNCTION: MENU 0x40b060
unsigned char check_highscore_etappe(unsigned char etappe, const char *file, int line);
// FUNCTION: MENU 0x40b090
unsigned char check_highscore_place(unsigned char place, const char *file, int line);
// FUNCTION: MENU 0x40b0f0
int check_slot(const char *file, int line, int slot);
// FUNCTION: MENU 0x40c430
void init_animated_buttons(void *ab);
// FUNCTION: MENU 0x40c890
void handle_animated_buttons(void *ab);
void add_animated_button(void *ab, int anim, int x0, int y0, int x1, int y1, int idx, int flags);
// FUNCTION: MENU 0x40e420
void clear_screen(int focus, int colour);
// FUNCTION: MENU 0x410830
void redraw_mouse(int focus);
// FUNCTION: MENU 0x4108c0
void show_mouse(int focus);
// FUNCTION: MENU 0x411b00
void destroy_form();
// FUNCTION: MENU 0x4130b0
int handle_messages_2();
int is_key_down(int key);
void wait_vblank_or_input();
void blit_screen_rect(int dst, int src, int x, int y, int w, int h, int flags);
void step_anim_1(void *a);
void step_anim_0(void *b);
void clip_blit_centered(int focus, int img, int x, int y, int flags);

struct Rect {
    long left, top, right, bottom;
};
// FUNCTION: MENU 0x40cfc0
void print_centered_text(int focus, Rect r, void *font, const char *text);

extern char font_stdfont[];
extern int display_width;
extern int display_height;

#pragma pack(push, 1)
struct Options {
    int sfx_on;
    int music_on;
    unsigned char sfx_vol;
    unsigned char music_vol;
    int resolution;
    int difficulty;
};
struct HighscoreEntry {
    char name[10];
    int time;
};
struct SaveSlot {
    char pad00[0x08];
    char name[10];           // +0x08 (0x43ec30 - 0x43ec28)
    char pad12[0x04];
    int etappe;              // +0x16 (0x43ec3e - 0x43ec28)
    char pad1a[0x08];
    unsigned char device;    // +0x22 (0x43ec4a - 0x43ec28)
    char pad23[0x08];
    int damage;              // +0x2b (0x43ec53 - 0x43ec28)
    char pad2f[0x2a];
    HighscoreEntry highscores[7][4]; // +0x59 (0x43ec81 - 0x43ec28)
    char pad[0x218 - 0x59 - 7 * 4 * 14];
};
#pragma pack(pop)

extern Options options;
extern int menu_music_buf;
extern int active_slot;
extern int won_game_flag;
// GLOBAL: MENU 0x43ec28
extern SaveSlot save_slots[];
extern const char *etappe_music[];

// FUNCTION: MENU 0x406920
void wait_esc_up()
{
    while (is_key_down(27))
        handle_messages_2();
}

// FUNCTION: MENU 0x406950
void wait_enter_up()
{
    while (is_key_down(13))
        handle_messages_2();
}

// FUNCTION: MENU 0x406980
void draw_main_damage(int focus)
{
    int frame = save_slots[check_slot(__FILE__, 159, active_slot)].damage / 10;
    if (frame > 9)
        frame = 9;
    if (frame < 0 || frame > 9)
        fatal_error("%s (%d) Damage frame incorrect: %d!", __FILE__, 171, frame);
    int img = m_af_image(__FILE__, 175, 20, frame);
    clip_blit_centered(focus, img, 349, 180, 2);
}

// FUNCTION: MENU 0x406a20
void draw_main_headers(int focus)
{
    Rect r1 = { 195, 71, 610, 94 };
    Rect r2 = { 195, 282, 459, 306 };
    Rect r3 = { 475, 282, 610, 306 };
    print_centered_text(focus, r1, font_stdfont, "Spelerinformatie");
    print_centered_text(focus, r2, font_stdfont, "Volgende etappe");
    print_centered_text(focus, r3, font_stdfont, "Besturing");
}

// FUNCTION: MENU 0x406c20
void draw_main_control_icon(int focus)
{
    int dev = save_slots[check_slot(__FILE__, 249, active_slot)].device;
    if (dev < 0 || dev >= 4)
        fatal_error("%s (%d) Incorrect control: %d", __FILE__, 254, dev);
    int img = m_af_image(__FILE__, 257, 21, dev);
    clip_blit_centered(focus, img, 506, 333, 2);
}

// FUNCTION: MENU 0x407130
void mm_close_screen(int clear_third)
{
    trace("mm_close_screen ( ) ,destroy form\n");
    wait_esc_up();
    wait_vblank_or_input();
    wait_enter_up();
    trace("Wait finished\n");
    destroy_form();
    trace("form destroyed\n");
    if (clear_third)
        clear_screen(2, 0);
    trace("exit () mm_close_screen ( ) ,destroy form\n");
}

#pragma pack(push, 1)
struct ButtonDef {
    int anim;
    char pad04[9];
    int flags;
    char pad11[0x25 - 0x11];
};
#pragma pack(pop)
struct Control {
    int x, y;
    int type;
    void *data;
    int state;
    int old_state;
    void *window;
};
extern ButtonDef main_btns[];
extern Control main_form[];

// FUNCTION: MENU 0x407190
void init_main_anim_buttons(void *ab)
{
    init_animated_buttons(ab);
    add_animated_button(ab, main_btns[0].anim, -100, main_form[0].y, main_form[0].x, main_form[0].y, 0, main_btns[0].flags);
    add_animated_button(ab, main_btns[1].anim, -100, main_form[1].y, main_form[1].x, main_form[1].y, 2, main_btns[1].flags);
    add_animated_button(ab, main_btns[2].anim, -100, main_form[2].y, main_form[2].x, main_form[2].y, 2, main_btns[2].flags);
    add_animated_button(ab, main_btns[3].anim, -100, main_form[3].y, main_form[3].x, main_form[3].y, 4, main_btns[3].flags);
    add_animated_button(ab, main_btns[4].anim, -100, main_form[4].y, main_form[4].x, main_form[4].y, 6, main_btns[4].flags);
    add_animated_button(ab, main_btns[5].anim, -100, main_form[5].y, main_form[5].x, main_form[5].y, 8, main_btns[5].flags);
    add_animated_button(ab, main_btns[6].anim, -100, main_form[6].y, main_form[6].x, main_form[6].y, 10, main_btns[6].flags);
}

// FUNCTION: MENU 0x4072c0
void mm_handle_anims(void *a, void *ab, void *b)
{
    blit_screen_rect(0, 1, 0, 0, display_width, display_height, 0);
    redraw_mouse(1);
    step_anim_1(a);
    handle_animated_buttons(ab);
    step_anim_0(b);
    show_mouse(1);
    flip();
}

// FUNCTION: MENU 0x4074e0
void stop_menu_music_buf()
{
    if (options.music_on && menu_music_buf != -1)
        stop_sound_buffer(&menu_music_buf);
}

// FUNCTION: MENU 0x407500
void start_menu_music_buf()
{
    if (options.music_on) {
        int etappe = save_slots[check_slot(__FILE__, 613, active_slot)].etappe % 7;
        if (etappe < 0 || etappe >= 7)
            fatal_error("%s (%d) Incorrect etappe nr! Etappe was:%d", __FILE__, 617, etappe);
        play_music_buffer(&menu_music_buf, etappe_music[etappe]);
    }
}

// FUNCTION: MENU 0x407580
void check_won_game()
{
    if (won_game_flag) {
        stop_menu_music_buf();
        if (!strcmp(save_slots[check_slot(__FILE__, 640, active_slot)]
                        .highscores[check_highscore_etappe(0, __FILE__, 640)]
                                   [check_highscore_place(0, __FILE__, 640)]
                        .name,
                    save_slots[check_slot(__FILE__, 640, active_slot)].name))
            play_win_movie();
        else
            play_lose_movie();
        save_slots[check_slot(__FILE__, 651, active_slot)].etappe = 0;
        start_menu_music_buf();
    }
}
