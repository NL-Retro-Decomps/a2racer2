// m_highscore.cpp: high-score menu screen.
#include <string.h>

#pragma auto_inline(off)

// FUNCTION: MENU 0x40d4b0
void trace(const char *fmt, ...);
// FUNCTION: MENU 0x40d650
void fatal_error(const char *fmt, ...);
// FUNCTION: MENU 0x40d6f0
void flip();
// FUNCTION: MENU 0x403590
void mbed_handle_anims(void *a, void *ab);
// FUNCTION: MENU 0x406ca0
void read_track_info(int track_idx, int *type_out, char *name_out, int max_len);
// FUNCTION: MENU 0x409660
void check_screenshot_key();
// FUNCTION: MENU 0x409c80
int m_af_image(const char *file, int line, int anim, int frame);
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
// FUNCTION: MENU 0x40b060
unsigned char check_highscore_etappe(unsigned char i, const char *file, int line);
// FUNCTION: MENU 0x40b090
unsigned char check_highscore_place(unsigned char i, const char *file, int line);
// FUNCTION: MENU 0x40b0f0
int check_slot(const char *file, int line, int slot);
// FUNCTION: MENU 0x40bae0
void copy_screen_to_front();
// FUNCTION: MENU 0x40bb10
void show_mouse_and_flip();
// FUNCTION: MENU 0x40c430
void init_animated_buttons(void *ab);
// FUNCTION: MENU 0x40ecb0
int get_font_color();
// FUNCTION: MENU 0x40ecf0
void set_font(void *font);
// FUNCTION: MENU 0x40f4f0
void set_font_color(int color);
// FUNCTION: MENU 0x40f670
int print_text(int surface, int x, int y, const char *fmt, ...);
// FUNCTION: MENU 0x40fcb0
void play_help(void *entries, int backup_surf);
// FUNCTION: MENU 0x410060
void mouse_hide();
// FUNCTION: MENU 0x4100c0
void mouse_show();
// FUNCTION: MENU 0x410120
void mouse_on();
// FUNCTION: MENU 0x410160
void mouse_off();
// FUNCTION: MENU 0x410970
void handle_mouse();
// FUNCTION: MENU 0x4110f0
void focus_control(int idx);
// FUNCTION: MENU 0x411b00
void destroy_form();
// FUNCTION: MENU 0x411ba0
void create_form(void *form);

struct Rect {
    long left, top, right, bottom;
};
// FUNCTION: MENU 0x40cfc0
void print_centered_text(int focus, Rect r, void *font, const char *text);
void clip_blit_centered(int focus, int img, int x, int y, int flags);
int is_key_down(int key);
void free_sound_buffer(int *buf);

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
extern int menu_music_buf;
extern char highscore_help[];

void add_animated_button(void *ab, int anim, int x0, int y0, int x1, int y1, int idx, int flags);
void load_pcx(int focus, const char *name, int flags);
void blit_screen_rect(int dst, int src, int x, int y, int w, int h, int flags);
void draw_highscore_header(int focus);
// FUNCTION: MENU 0x405220
void draw_highscore_table(int focus, int etappe);
void run_animated_buttons(void *ab, int speed);
void wait_esc_up();
void wait_vblank_or_input();
void wait_enter_up();

extern int display_width;
extern int display_height;
extern int active_slot;

#pragma pack(push, 1)
struct HighscoreEntry {
    unsigned char car;       // +0x00 (0x43ec80)
    char name[9];            // +0x01 (0x43ec81)
    int time;                // +0x0a (0x43ec8a)
};
struct SaveSlot {
    char pad00[0x16];
    int etappe;              // +0x16 (0x43ec3e - 0x43ec28)
    char pad1a[0x3d];
    unsigned char max_etappe; // +0x57 (0x43ec7f - 0x43ec28)
    HighscoreEntry highscores[8][4]; // +0x58 (0x43ec80 - 0x43ec28)
};
struct ButtonDef {
    int anim;
    char pad04[9];
    int flags;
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

extern char font_stdfont[];
// GLOBAL: MENU 0x43ec28
extern SaveSlot save_slots[];
extern ButtonDef mhigh_btn;
extern Control mhigh_form[];

// FUNCTION: MENU 0x404f50
void draw_highscore_header(int focus)
{
    set_font(font_stdfont);
    print_text(focus, 307, 76, "    Naam         Auto        Tijd");
}

// FUNCTION: MENU 0x404f80
void draw_highscore_rows(int focus, int etappe)
{
    blit_screen_rect(2, focus, 304, 103, 617, 458, 0);
    if (!save_slots[check_slot(__FILE__, 73, active_slot)].etappe)
        return;
    set_font(font_stdfont);
    int old_color = get_font_color();
    set_font_color(58);
    if (save_slots[check_slot(__FILE__, 85, active_slot)].etappe >= etappe) {
        for (int p = 0; p < 4; p++) {
            int y = 108 + p * 36;
            print_text(focus, 325, y,
                       save_slots[check_slot(__FILE__, 89, active_slot)]
                           .highscores[check_highscore_etappe(etappe, __FILE__, 89)]
                                      [check_highscore_place(p, __FILE__, 89)]
                           .name);
            int t = save_slots[check_slot(__FILE__, 91, active_slot)]
                        .highscores[check_highscore_etappe(etappe, __FILE__, 91)]
                                   [check_highscore_place(p, __FILE__, 91)]
                        .time;
            print_text(focus, 540, y, "%02d:%02d", t / 60, t % 60);
            int car = save_slots[check_slot(__FILE__, 95, active_slot)]
                          .highscores[check_highscore_etappe(etappe, __FILE__, 95)]
                                     [check_highscore_place(p, __FILE__, 95)]
                          .car;
            int max_cars = anims[57].count;
            if (car < 0 || car >= max_cars)
                fatal_error("%s (%d) Incorrect car saved! car = %d", __FILE__, 101, car);
            int img = m_af_image(__FILE__, 104, 57, car);
            clip_blit_centered(focus, img, 460, y + 10, 0);
        }
    }
    set_font_color(old_color);
}

// FUNCTION: MENU 0x405220
void draw_highscore_table(int focus, int selected)
{
    struct TabPos {
        int x, y;
    };
    TabPos tabs[8] = {
        { 177, 59 }, { 177, 104 }, { 177, 149 }, { 177, 194 },
        { 177, 239 }, { 177, 284 }, { 177, 329 }, { 177, 374 }
    };
    int type;
    char part1[32];
    char name[64];
    int tab_count = anims[59].count;
    if (tab_count < 8)
        fatal_error("%s (%d) Tabblad animatie heeft niet alle tabbladen!\nAantal tabbladen in anim:%d", __FILE__, 149, tab_count);
    if (selected < 0 || selected >= 8)
        fatal_error("%s (%d) Incorrect selected tabblad: %d", __FILE__, 155, selected);
    for (int i = 0; i < 8; i++) {
        set_font(font_stdfont);
        int old_color = get_font_color();
        int img;
        if (i == selected) {
            img = m_af_image(__FILE__, 169, 59, i);
            set_font_color(31);
        } else {
            img = m_af_image(__FILE__, 176, 58, i);
            set_font_color(116);
        }
        clip_blit_centered(focus, img, tabs[i].x, tabs[i].y, 2);
        if (i == 0) {
            Rect r;
            r.left = 182;
            r.top = 59;
            r.right = 285;
            r.bottom = 109;
            print_centered_text(focus, r, font_stdfont, "TOTAAL");
        } else {
            read_track_info(i - 1, &type, name, 64);
            char *dash = strchr(name, '-');
            if (!dash) {
                Rect r;
                r.left = 182;
                r.top = tabs[i].y;
                r.right = 285;
                r.bottom = tabs[i].y + 50;
                print_centered_text(focus, r, font_stdfont, name);
            } else {
                int len = dash - name;
                strncpy(part1, name, len);
                part1[len] = 0;
                Rect r1;
                r1.left = 182;
                r1.top = tabs[i].y + 7;
                r1.right = 285;
                r1.bottom = tabs[i].y + 25;
                print_centered_text(focus, r1, font_stdfont, part1);
                Rect r2;
                r2.left = 182;
                r2.top = tabs[i].y + 25;
                r2.right = 285;
                r2.bottom = tabs[i].y + 36;
                print_centered_text(focus, r2, font_stdfont, dash);
            }
        }
        set_font_color(old_color);
    }
    draw_highscore_rows(focus, selected);
    int map_img = m_af_image(__FILE__, 240, 0, selected);
    clip_blit_centered(focus, map_img, 304, 258, 2);
}

// FUNCTION: MENU 0x4054f0
void init_mhigh_anim_buttons(void *ab)
{
    init_animated_buttons(ab);
    add_animated_button(ab, mhigh_btn.anim, -100, mhigh_form[0].y, mhigh_form[0].x, mhigh_form[0].y, 0, mhigh_btn.flags);
}

// FUNCTION: MENU 0x405530
void mhigh_open_screen(void *ab1, void *ab2)
{
    trace("Entry mhigh_open_screen\n");
    load_pcx(1, "hiscore.pcx", 31);
    blit_screen_rect(1, 2, 0, 0, display_width, display_height, 0);
    draw_highscore_header(1);
    draw_highscore_table(1, save_slots[check_slot(__FILE__, 283, active_slot)].max_etappe);
    mouse_hide();
    flip();
    mouse_show();
    init_mhigh_anim_buttons(ab2);
    run_animated_buttons(ab1, 6);
}

// FUNCTION: MENU 0x4055e0
void mhigh_close_screen()
{
    trace("mhigh_close_screen() , destroy form\n");
    wait_esc_up();
    wait_vblank_or_input();
    wait_enter_up();
    destroy_form();
}

// FUNCTION: MENU 0x405610
void mhigh_create_form()
{
    create_form(mhigh_form);
    load_pcx(2, "hiscore.pcx", 31);
}

struct AnimHeader {
    int pad[12];
    int done;                // +0x30 (0x44 - 0x14)
    int pad2[2];             // total 0x3c bytes (0x50 - 0x14)
};
struct AnimButtons {
    int count;               // +0x00
    int all_done;            // +0x04 (0x54 - 0x50)
    char pad[0x5ac - 0x40 - 8];
};

// FUNCTION: MENU 0x405630
int run_highscore_menu()
{
    int sfx = -1;
    AnimHeader hdr;
    AnimButtons ab;
    int running = 1;
    int animating = 1;
    mhigh_open_screen(&hdr, &ab);
    while (running) {
        check_screenshot_key();
        mbed_handle_anims(&hdr, &ab);
        if (animating) {
            if (ab.all_done && hdr.done) {
                animating = 0;
                mhigh_create_form();
            } else {
                handle_mouse();
            }
        } else {
            int res = handle_menu_input();
            switch (res) {
            case 10000:
                focus_control(0);
            case 0:
                play_sfx_buffer(&sfx, "klik.wav");
                running = 0;
                free_sound_buffer(&sfx);
                break;
            case 1:
                while (is_key_down(1))
                    ;
                mouse_off();
                blit_screen_rect(0, 2, 0, 0, display_width, display_height, 0);
                play_sfx_buffer(&sfx, "klik.wav");
                free_sound_buffer(&sfx);
                {
                    int old_vol = get_sound_buffer_volume(menu_music_buf);
                    set_sound_buffer_volume_raw(&menu_music_buf, -2000);
                    play_help(highscore_help, 1);
                    set_sound_buffer_volume_raw(&menu_music_buf, old_vol);
                }
                mouse_on();
                break;
            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
                {
                    int idx = res - 2;
                    copy_screen_to_front();
                    draw_highscore_table(1, idx);
                    show_mouse_and_flip();
                    save_slots[check_slot(__FILE__, 482, active_slot)].max_etappe = (unsigned char)idx;
                }
                break;
            case 10002:
                play_sfx_buffer(&sfx, "click3.wav");
                focus_control(next_button(1));
                free_sound_buffer(&sfx);
                break;
            case 10001:
                play_sfx_buffer(&sfx, "click3.wav");
                focus_control(prev_button(1));
                free_sound_buffer(&sfx);
                break;
            }
        }
    }
    mhigh_close_screen();
    return 0;
}
