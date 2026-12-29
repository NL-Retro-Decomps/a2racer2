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
// FUNCTION: MENU 0x40bc10
void set_anim_obj_f20(void *a, int anim);
// FUNCTION: MENU 0x40bd00
void init_anim_data(int x, int y, int anim, void *a, int bg_anim);
// FUNCTION: MENU 0x40c320
void init_animated_header(void *h, int frame);
// FUNCTION: MENU 0x40c430
void init_animated_buttons(void *ab);
// FUNCTION: MENU 0x40c890
void handle_animated_buttons(void *ab);
// FUNCTION: MENU 0x40e200
void copy_third_to_front();
// FUNCTION: MENU 0x40e420
void clear_screen(int focus, int colour);
// FUNCTION: MENU 0x40ecb0
int get_font_color();
// FUNCTION: MENU 0x40ecf0
void set_font(void *font);
// FUNCTION: MENU 0x40f4f0
void set_font_color(int color);
// FUNCTION: MENU 0x40f670
int print_text(int surface, int x, int y, const char *fmt, ...);
// FUNCTION: MENU 0x410060
void mouse_hide();
// FUNCTION: MENU 0x4100c0
void mouse_show();
void load_pcx(int focus, const char *name, int flags);
void draw_main_etappe(int focus);
// FUNCTION: MENU 0x410830
void redraw_mouse(int focus);
// FUNCTION: MENU 0x4108c0
void show_mouse(int focus);
// FUNCTION: MENU 0x410a10
void set_ini_filename(const char *name);
// FUNCTION: MENU 0x410b40
int read_ini_value_setting(const char *section, const char *key);
// FUNCTION: MENU 0x410b80
int read_ini_string_setting(const char *section, const char *key, char *out, int size);
// FUNCTION: MENU 0x410bd0
int get_ini_arguments_online(char *line, int flag);
// FUNCTION: MENU 0x410d30
int get_ini_argument_value(int idx);
// FUNCTION: MENU 0x410d80
void get_ini_argument_string(int idx, char *out, int max_len);
// FUNCTION: MENU 0x411b00
void destroy_form();
// FUNCTION: MENU 0x4130b0
int handle_messages_2();
int is_key_down(int key);
void wait_vblank_or_input();
void add_animated_button(void *ab, int anim, int x0, int y0, int x1, int y1, int idx, const char *label);
void blit_screen_rect(int dst, int src, int x, int y, int w, int h, int flags);
void step_anim_1(void *a);
void step_anim_0(void *b);
void clip_blit_centered(int focus, int img, int x, int y, int flags);

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *out, const char *fmt, ...);
struct Rect {
    long left, top, right, bottom;
};
// FUNCTION: MENU 0x40cfc0
void print_centered_text(int focus, Rect r, void *font, const char *text);
// FUNCTION: MENU 0x40d040
void get_centered_text(Rect r, Rect *out, void *font, const char *text);

struct Sprite {
    void *data;
    void *surface;
    int width;
    int height;
    int f10, f14, f18, f1c;
};
extern Sprite *track_data;
extern char font_midfont[];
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
    unsigned char flag;      // +0x00 (0x43ec80)
    char name[9];            // +0x01 (0x43ec81)
    int time;                // +0x0a (0x43ec8a)
};
struct SaveSlot {
    char pad00[0x08];
    char name[10];           // +0x08 (0x43ec30 - 0x43ec28)
    int car;                 // +0x12 (0x43ec3a - 0x43ec28)
    int etappe;              // +0x16 (0x43ec3e - 0x43ec28)
    int f1a;                 // +0x1a (0x43ec42 - 0x43ec28)
    int money;               // +0x1e (0x43ec46 - 0x43ec28)
    unsigned char device;    // +0x22 (0x43ec4a - 0x43ec28)
    char pad23[0x08];
    int damage;              // +0x2b (0x43ec53 - 0x43ec28)
    char pad2f[0x29];
    HighscoreEntry highscores[8][4]; // +0x58 (0x43ec80 - 0x43ec28)
};
#pragma pack(pop)

struct CarInfo {
    int f00;                 // +0x00 (0x42df50)
    int anim;                // +0x04 (0x42df54)
    char pad08[0x30 - 8];
};
extern CarInfo car_infos[];
extern int g_43e7d4;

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

// FUNCTION: MENU 0x406ad0
void draw_main_player_info(int focus)
{
    set_font(font_stdfont);
    int old_color = get_font_color();
    set_font_color(31);
    print_text(focus, 207, 114, "Naam");
    print_text(focus, 207, 145, "Budget");
    print_text(focus, 207, 201, "Schade");
    set_font_color(58);
    print_text(focus, 297, 114, "%s", save_slots[check_slot(__FILE__, 226, active_slot)].name);
    print_text(focus, 297, 145, "Fl %d", save_slots[check_slot(__FILE__, 228, active_slot)].money);
    print_text(focus, 297, 201, "%d %%", save_slots[check_slot(__FILE__, 229, active_slot)].damage);
    set_font_color(old_color);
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

// FUNCTION: MENU 0x406ca0
void read_track_info(int track_idx, int *type_out, char *name_out, int max_len)
{
    char key[4];
    char line[200];
    trace("Entry read_track_info\n");
    set_ini_filename("raser.ini");
    int count = read_ini_value_setting("maps", "COUNT");
    if (count <= 0 || count > 20)
        fatal_error("(show_track) %s(%d) : Invalid nr of tracks %d", __FILE__, 288, count);
    wsprintfA(key, "%d", track_idx);
    read_ini_string_setting("maps", key, line, 199);
    if (!strlen(line))
        fatal_error("(show_track) %s(%d) : No valid ini settings for track %d", __FILE__, 298, track_idx);
    int nargs = get_ini_arguments_online(line, 0);
    if (nargs != 11)
        fatal_error("(load_track_info) %s(%d) : Invalid number of arguments for track %d\nnr_args=%d, INI ARGS=%d", __FILE__, 307, track_idx, nargs, 11);
    *type_out = get_ini_argument_value(0);
    get_ini_argument_string(8, line, 30);
    if ((int)strlen(line) > max_len)
        fatal_error("%s(%d) Not enough memory allocated for track name.", __FILE__, 317);
    strcpy(name_out, _strupr(line));
}

// FUNCTION: MENU 0x406e20
void draw_main_etappe(int focus)
{
    int type;
    Rect out;
    char name[32];
    char type_str[64];
    int etappe = save_slots[check_slot(__FILE__, 339, active_slot)].etappe;
    if (etappe >= 7)
        etappe = 0;
    read_track_info(etappe, &type, name, 30);
    trace("Track type: %d, Track name:%s\n", type, name);
    int img = m_af_image(__FILE__, 351, 19, type);
    Rect box = { 214, 340, 214 + track_data[img].width, 340 + track_data[img].height };
    clip_blit_centered(focus, img, 214, 340, 2);
    get_centered_text(box, &out, font_midfont, name);
    set_font(font_midfont);
    print_text(focus, out.left, 365, name);
    if (!type)
        strcpy(type_str, "Kwalificatie");
    else
        strcpy(type_str, "Stedenrace");
    get_centered_text(box, &out, font_stdfont, type_str);
    set_font(font_stdfont);
    print_text(focus, out.left, 345, type_str);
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
    const char *label;       // +0x0d (0x42ebdd - 0x42ebd0)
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
void init_main_anim_buttons(void *ab);

// FUNCTION: MENU 0x406fd0
void mm_open_screen(int full_init, void *hdr, void *ab, void *car_anim)
{
    trace("Entry mm_open_screen\n");
    load_pcx(1, "hoofd.pcx", 31);
    draw_main_etappe(1);
    draw_main_damage(1);
    draw_main_player_info(1);
    draw_main_control_icon(1);
    draw_main_headers(1);
    if (full_init) {
        if (won_game_flag && !g_43e7d4)
            main_btns[0].label = "Restart";
        else
            main_btns[0].label = "Start";
        mouse_hide();
        flip();
        mouse_show();
        init_main_anim_buttons(ab);
        init_animated_header(hdr, 1);
        init_anim_data(432, 107, car_infos[save_slots[check_slot(__FILE__, 428, active_slot)].car].anim, car_anim, 22);
    } else {
        set_anim_obj_f20(car_anim, car_infos[save_slots[check_slot(__FILE__, 433, active_slot)].car].anim);
        copy_third_to_front();
        mouse_hide();
        flip();
        mouse_show();
    }
}

// FUNCTION: MENU 0x407190
void init_main_anim_buttons(void *ab)
{
    init_animated_buttons(ab);
    add_animated_button(ab, main_btns[0].anim, -100, main_form[0].y, main_form[0].x, main_form[0].y, 0, main_btns[0].label);
    add_animated_button(ab, main_btns[1].anim, -100, main_form[1].y, main_form[1].x, main_form[1].y, 2, main_btns[1].label);
    add_animated_button(ab, main_btns[2].anim, -100, main_form[2].y, main_form[2].x, main_form[2].y, 2, main_btns[2].label);
    add_animated_button(ab, main_btns[3].anim, -100, main_form[3].y, main_form[3].x, main_form[3].y, 4, main_btns[3].label);
    add_animated_button(ab, main_btns[4].anim, -100, main_form[4].y, main_form[4].x, main_form[4].y, 6, main_btns[4].label);
    add_animated_button(ab, main_btns[5].anim, -100, main_form[5].y, main_form[5].x, main_form[5].y, 8, main_btns[5].label);
    add_animated_button(ab, main_btns[6].anim, -100, main_form[6].y, main_form[6].x, main_form[6].y, 10, main_btns[6].label);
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

// FUNCTION: MENU 0x407320
void reset_slot_progress()
{
    save_slots[check_slot(__FILE__, 559, active_slot)].etappe = 0;
    save_slots[check_slot(__FILE__, 560, active_slot)].f1a = 0;
    for (int e = 0; e < 8; e++) {
        for (int p = 0; p < 4; p++) {
            save_slots[check_slot(__FILE__, 567, active_slot)]
                .highscores[check_highscore_etappe(e, __FILE__, 567)]
                           [check_highscore_place(p, __FILE__, 567)]
                .flag = 0;
            save_slots[check_slot(__FILE__, 568, active_slot)]
                .highscores[check_highscore_etappe(e, __FILE__, 568)]
                           [check_highscore_place(p, __FILE__, 568)]
                .name[0] = 0;
            save_slots[check_slot(__FILE__, 569, active_slot)]
                .highscores[check_highscore_etappe(e, __FILE__, 569)]
                           [check_highscore_place(p, __FILE__, 569)]
                .time = 0;
        }
    }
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

// FUNCTION: MENU 0x4025a0
int ja_nee_req(const char *msg, const char *title);
// FUNCTION: MENU 0x4035f0
int run_bediening_menu();
// FUNCTION: MENU 0x4046f0
int run_garage_menu(int arg);
// FUNCTION: MENU 0x405630
int run_highscore_menu();
// FUNCTION: MENU 0x4081b0
int run_nspeler_menu(int arg);
// FUNCTION: MENU 0x409190
int run_opties_menu(int *music_buf, const char *music_name);
// FUNCTION: MENU 0x409660
void check_screenshot_key();
// FUNCTION: MENU 0x409d00
int handle_menu_input();
// FUNCTION: MENU 0x409de0
int prev_button(int count);
// FUNCTION: MENU 0x409e00
int next_button(int count);
// FUNCTION: MENU 0x40a170
void play_sfx_buffer(int *buf, const char *name);
// FUNCTION: MENU 0x40a210
int set_sound_buffer_volume_raw(int *buf, int vol);
// FUNCTION: MENU 0x40a250
int get_sound_buffer_volume(int buf);
// FUNCTION: MENU 0x40fcb0
void play_help(void *entries, int backup_surf);
// FUNCTION: MENU 0x410120
void mouse_on();
// FUNCTION: MENU 0x410160
void mouse_off();
// FUNCTION: MENU 0x410970
void handle_mouse();
// FUNCTION: MENU 0x4110f0
void focus_control(int idx);
// FUNCTION: MENU 0x411ba0
void create_form(void *form);
void blit_screen_rect(int dst, int src, int x, int y, int w, int h, int flags);
int is_key_down(int key);
void free_sound_buffer(int *buf);

// GLOBAL: MENU 0x43e70c
extern int show_highscore_on_enter;
extern Control main_form[];
extern char main_help[];

struct SpecialAnimStub {
    char pad[0x24];
};
struct AnimHeader {
    char pad[0x3c];
};
struct AnimButtons {
    int count;
    int all_done;
    char pad[0x56c - 8];
};

// FUNCTION: MENU 0x4076a0
int run_main_menu()
{
    int sfx;
    SpecialAnimStub sa;
    AnimHeader hdr;
    AnimButtons ab;
    int running = 1;
    int ret = 0xff;
    sfx = -1;
    int animating = 1;
    if (show_highscore_on_enter) {
        run_highscore_menu();
        check_won_game();
    }
    mm_open_screen(1, &hdr, &ab, &sa);
    while (running) {
        if (is_key_down(0x11) && is_key_down(0x20) && is_key_down(0x4d))
            save_slots[check_slot(__FILE__, 698, active_slot)].money = 700000;
        check_screenshot_key();
        mm_handle_anims(&hdr, &ab, &sa);
        if (animating) {
            if (ab.all_done) {
                animating = 0;
                create_form(main_form);
            } else {
                handle_mouse();
                continue;
            }
        }
        switch (handle_menu_input()) {
        case 7:
            while (is_key_down(1))
                ;
            mouse_off();
            blit_screen_rect(0, 2, 0, 0, display_width, display_height, 0);
            play_sfx_buffer(&sfx, "klik.wav");
            free_sound_buffer(&sfx);
            {
                int old_vol = get_sound_buffer_volume(menu_music_buf);
                set_sound_buffer_volume_raw(&menu_music_buf, -2000);
                play_help(main_help, 1);
                set_sound_buffer_volume_raw(&menu_music_buf, old_vol);
            }
            mouse_on();
            break;
        case 0:
            if (save_slots[check_slot(__FILE__, 794, active_slot)].etappe >= 7)
                reset_slot_progress();
            play_sfx_buffer(&sfx, "motor.wav");
            mm_close_screen(0);
            ret = 40;
            running = 0;
            break;
        case 1:
            play_sfx_buffer(&sfx, "klik.wav");
            mm_close_screen(0);
            run_garage_menu(0);
            mm_open_screen(1, &hdr, &ab, &sa);
            animating = 1;
            break;
        case 2:
            play_sfx_buffer(&sfx, "klik.wav");
            mm_close_screen(0);
            free_sound_buffer(&sfx);
            run_bediening_menu();
            mm_open_screen(1, &hdr, &ab, &sa);
            animating = 1;
            break;
        case 3:
            play_sfx_buffer(&sfx, "klik.wav");
            mm_close_screen(0);
            free_sound_buffer(&sfx);
            run_opties_menu(&menu_music_buf, etappe_music[save_slots[check_slot(__FILE__, 825, active_slot)].etappe]);
            mm_open_screen(1, &hdr, &ab, &sa);
            animating = 1;
            break;
        case 4:
            play_sfx_buffer(&sfx, "klik.wav");
            mm_close_screen(0);
            free_sound_buffer(&sfx);
            run_highscore_menu();
            mm_open_screen(1, &hdr, &ab, &sa);
            animating = 1;
            break;
        case 5:
            play_sfx_buffer(&sfx, "klik.wav");
            free_sound_buffer(&sfx);
            mm_close_screen(0);
            if (!ja_nee_req("Weet je zeker dat je de race wilt onderbreken?", "Nieuwe speler")) {
                mm_open_screen(0, &hdr, &ab, &sa);
                animating = 1;
            } else {
                stop_sound_buffer(&sfx);
                run_nspeler_menu(0);
                mm_open_screen(1, &hdr, &ab, &sa);
                animating = 1;
            }
            break;
        case 10000:
            focus_control(6);
        case 6:
            play_sfx_buffer(&sfx, "klik.wav");
            free_sound_buffer(&sfx);
            mm_close_screen(0);
            if (!ja_nee_req("Wil je het spel beeindigen?", "Einde")) {
                mm_open_screen(0, &hdr, &ab, &sa);
                animating = 1;
            } else {
                mm_open_screen(0, &hdr, &ab, &sa);
                running = 0;
                ret = 0xff;
            }
            break;
        case 10002:
            play_sfx_buffer(&sfx, "click3.wav");
            focus_control(next_button(7));
            free_sound_buffer(&sfx);
            break;
        case 10001:
            play_sfx_buffer(&sfx, "click3.wav");
            focus_control(prev_button(7));
            free_sound_buffer(&sfx);
            break;
        }
    }
    free_sound_buffer(&sfx);
    mm_close_screen(1);
    return ret;
}

extern char ja_btn_data_main[];
extern char nee_btn_data_main[];
// SYNTHETIC: MENU 0x407b90
// $E2
// SYNTHETIC: MENU 0x407ba0
// $E1
Control ja_nee_form_main[3] = {
    { (display_width - 401) / 2 + 26,  (display_height - 222) / 2 + 184, 1, ja_btn_data_main,  1 },
    { (display_width - 401) / 2 + 216, (display_height - 222) / 2 + 184, 1, nee_btn_data_main, 3 },
    { -1, -1, -1, 0, -1 },
};
