// m_garage.cpp: garage/repairs menu screen.
#include <string.h>
#pragma auto_inline(off)

// FUNCTION: MENU 0x40d4b0
void trace(const char *fmt, ...);
// FUNCTION: MENU 0x40d650
void fatal_error(const char *fmt, ...);
// FUNCTION: MENU 0x40d6f0
void flip();
// FUNCTION: MENU 0x406920
void wait_esc_up();
// FUNCTION: MENU 0x406950
void wait_enter_up();
// FUNCTION: MENU 0x409c80
int m_af_image(const char *file, int line, int anim, int frame);
// FUNCTION: MENU 0x40a170
void play_sfx_buffer(int *buf, const char *name);
// FUNCTION: MENU 0x40b0f0
int check_slot(const char *file, int line, int slot);
// FUNCTION: MENU 0x40bb20
int point_in_rect(int x, int y, int w, int h, int px, int py);
// FUNCTION: MENU 0x40bb60
void get_anim_size(int anim, int *w, int *h);
// FUNCTION: MENU 0x40c250
void init_anim_text(const char *str, int x, int y, int f14, int f18, void *at);
// FUNCTION: MENU 0x40c320
void init_animated_header(void *h, int frame);
// FUNCTION: MENU 0x40c430
void init_animated_buttons(void *ab);
// FUNCTION: MENU 0x40c890
void handle_animated_buttons(void *ab);
// FUNCTION: MENU 0x40c8f0
void draw_bar_panel(int focus, int x, int y, int anim, int *vals, int count);
// FUNCTION: MENU 0x40cef0
void calc_car_stats(int *out, int count);
// FUNCTION: MENU 0x40e200
void copy_third_to_front();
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
// FUNCTION: MENU 0x405c20
void draw_kopen_car_info(int focus, void *car);
struct CarInfo {
    char pad[0x30];
};
extern CarInfo car_infos[];
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *out, const char *fmt, ...);

struct Rect {
    long left, top, right, bottom;
};
// FUNCTION: MENU 0x40d040
void get_centered_text(Rect r, Rect *out, void *font, const char *text);
void clip_blit_centered(int focus, int img, int x, int y, int flags);

struct Sprite {
    void *data;
    void *surface;
    int width;
    int height;
    int f10, f14, f18, f1c;
};
extern Sprite *track_data;
extern char font_stdfont[];
// FUNCTION: MENU 0x4102e0
void get_mouse_pos(long *x, long *y, int *buttons);
// FUNCTION: MENU 0x410830
void redraw_mouse(int focus);
// FUNCTION: MENU 0x4108c0
void show_mouse(int focus);
// FUNCTION: MENU 0x410fe0
void enable_control(int index);
// FUNCTION: MENU 0x411060
void disable_control(int index);
// FUNCTION: MENU 0x4110f0
void focus_control(int index);
// FUNCTION: MENU 0x411b00
void destroy_form();
// FUNCTION: MENU 0x411ba0
void create_form(void *form);

void wait_vblank_or_input();
void add_animated_button(void *ab, int anim, int x0, int y0, int x1, int y1, int idx, int flags);
void blit_screen_rect(int dst, int src, int x, int y, int w, int h, int flags);
void stretch_blit(int dst, int src, int sx0, int sy0, int sx1, int sy1, int dx0, int dy0, int dx1, int dy1, int flags);
void step_anim_a(void *a);
void step_anim_b(void *b);
// FUNCTION: MENU 0x4043e0
void draw_garage_items(int force_clear);
void draw_garage_info(int focus);
void draw_bar_delta(int focus, int x, int y, int idx, int val, int delta, int frame);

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
extern unsigned long garage_bar_time;
extern int garage_bar_frame;

extern int active_slot;
#pragma pack(push, 1)
struct SaveSlot {
    char pad00[0x12];
    int car;                 // +0x12 (0x43ec3a - 0x43ec28)
    char pad16[0x08];
    int money;               // +0x1e (0x43ec46 - 0x43ec28)
    char pad22[0x01];
    int upgrades[6];         // +0x23 (0x43ec4b - 0x43ec28); upgrades[2] at +0x2b is damage!
    char pad3b[0x218 - 0x3b];
};
#pragma pack(pop)
// GLOBAL: MENU 0x43ec28
extern SaveSlot save_slots[];

extern int display_width;
extern int display_height;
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
extern ButtonDef garage_btns[];
extern Control garage_form[];
extern int garage_selected_item;

struct GarageItem {
    int anim;                // +0x00 (0x42b8b8)
    int x, y;                // +0x04 (0x42b8bc), +0x08 (0x42b8c0)
    char name[64];           // +0x0c (0x42b8c4)
    int prices[7];           // +0x4c (0x42b904)
    int deltas[4];           // +0x68 (0x42b920), total 0x78 bytes
};
extern GarageItem garage_items[6];

// FUNCTION: MENU 0x403a30
int check_item(const char *file, int line, int index)
{
    if (index < 0 || index >= 6)
        fatal_error("%s (%d) Illegal value for item index! Index was: %d", file, line, index);
    return index;
}

// FUNCTION: MENU 0x403a60
int check_car(const char *file, int line, int index)
{
    if (index < 0 || index >= 7)
        fatal_error("%s (%d) Illegal value for car index! Index was: %d", file, line, index);
    return index;
}

// FUNCTION: MENU 0x403a90
void play_garage_item_sound(int item)
{
    int snd = -1;
    const char *sounds[6] = { "motor.wav", "banden.wav", "repair.wav", "banden.wav", "antiblok.wav", "versne~1.wav" };
    if (item < 0 || item >= 6)
        fatal_error("%s (%d) Illegal itemnr:%d", __FILE__, 118, item);
    play_sfx_buffer(&snd, sounds[item]);
}

// FUNCTION: MENU 0x403b10
void init_garage_anim_buttons(void *ab)
{
    init_animated_buttons(ab);
    add_animated_button(ab, garage_btns[0].anim, -100, garage_form[0].y, garage_form[0].x, garage_form[0].y, 0, garage_btns[0].flags);
    add_animated_button(ab, garage_btns[1].anim, -100, garage_form[1].y, garage_form[1].x, garage_form[1].y, 2, garage_btns[1].flags);
    add_animated_button(ab, garage_btns[2].anim, -100, garage_form[2].y, garage_form[2].x, garage_form[2].y, 4, garage_btns[2].flags);
}

// FUNCTION: MENU 0x403ba0
void draw_garage_item_btn(int focus, int item, int frame, int price)
{
    int sfx = -1;
    Rect out;
    char buf[64];
    if (item < 0 || item >= 6)
        fatal_error("%s (%d) Incorrect button nr: %d", __FILE__, 163, item);
    int max_frames = anims[garage_items[item].anim].count;
    if (frame < 0 || frame >= max_frames)
        fatal_error("%s (%d) Incorrect frame nr: %d", __FILE__, 171, frame);
    if (frame == 1)
        play_sfx_buffer(&sfx, "glow.wav");
    int img = m_af_image(__FILE__, 180, garage_items[item].anim, frame);
    clip_blit_centered(focus, img, garage_items[item].x, garage_items[item].y, 2);
    int img_h = track_data[img].height;
    set_font(font_stdfont);
    int old_color = get_font_color();
    Rect r = { garage_items[item].x, garage_items[item].y, garage_items[item].x + 133, garage_items[item].y + 109 };
    get_centered_text(r, &out, font_stdfont, garage_items[item].name);
    print_text(focus, out.left, garage_items[item].y + 3, garage_items[item].name);
    if (frame != 3) {
        set_font_color(58);
        wsprintfA(buf, "Fl %d", price);
        get_centered_text(r, &out, font_stdfont, buf);
        print_text(focus, out.left, garage_items[item].y + (img_h - 20), buf);
    }
    set_font_color(old_color);
}

// FUNCTION: MENU 0x403da0
void draw_garage_info(int focus)
{
    unsigned char state;
    int price;
    for (int i = 0; i < 6; i++) {
        if (i == 2) {
            if (!save_slots[check_slot(__FILE__, 238, active_slot)].upgrades[2]) {
                state = 3;
            } else {
                price = garage_items[check_item(__FILE__, 245, 2)].prices[check_car(__FILE__, 245, save_slots[check_slot(__FILE__, 245, active_slot)].car)] * save_slots[check_slot(__FILE__, 245, active_slot)].upgrades[2];
                if (save_slots[check_slot(__FILE__, 248, active_slot)].money >= price) {
                    if (garage_selected_item == 2)
                        state = 1;
                    else
                        state = 0;
                } else
                    state = 2;
            }
        } else {
            price = garage_items[check_item(__FILE__, 270, i)].prices[check_car(__FILE__, 270, save_slots[check_slot(__FILE__, 270, active_slot)].car)];
            if (save_slots[check_slot(__FILE__, 273, active_slot)].upgrades[i])
                state = 3;
            else if (save_slots[check_slot(__FILE__, 280, active_slot)].money >= price) {
                if (garage_selected_item == i)
                    state = 1;
                else
                    state = 0;
            } else
                state = 2;
        }
        draw_garage_item_btn(focus, i, state, price);
    }
}

// FUNCTION: MENU 0x403fc0
void mr_open_screen(void *ab, void *hdr, void *at1, void *at2, int full_init)
{
    Rect r_budget = { 301, 74, 401, 92 };
    Rect r_damage = { 498, 74, 598, 92 };
    Rect out1, out2;
    int stats[4];
    char buf[64];
    if (full_init) {
        load_pcx(1, "garage.pcx", 31);
        set_font(font_stdfont);
        int old_color = get_font_color();
        set_font_color(31);
        print_text(1, 238, 76, "BUDGET");
        print_text(1, 430, 76, "SCHADE");
        set_font_color(old_color);
    } else {
        copy_third_to_front();
        load_pcx(2, "garage.pcx", 31);
        blit_screen_rect(2, 1, 186, 66, 618, 462, 0);
    }
    mouse_hide();
    garage_selected_item = -1;
    draw_garage_info(1);
    int car = save_slots[check_slot(__FILE__, 361, active_slot)].car;
    calc_car_stats(stats, 4);
    draw_bar_panel(1, 186, 102, 35, stats, 4);
    draw_kopen_car_info(1, &car_infos[car]);
    flip();
    mouse_show();
    if (full_init) {
        init_garage_anim_buttons(ab);
        init_animated_header(hdr, 2);
    }
    wsprintfA(buf, "Fl %d", save_slots[check_slot(__FILE__, 386, active_slot)].money);
    get_centered_text(r_budget, &out1, font_stdfont, buf);
    init_anim_text(buf, out1.left, out1.top, 58, 62, at1);
    wsprintfA(buf, "%d %%", save_slots[check_slot(__FILE__, 392, active_slot)].upgrades[2]);
    get_centered_text(r_damage, &out2, font_stdfont, buf);
    init_anim_text(buf, out2.left, out2.top, 58, 62, at2);
}

// FUNCTION: MENU 0x404280
void mr_close_screen()
{
    trace("mr_close_screen() ,destroy form\n");
    wait_esc_up();
    wait_vblank_or_input();
    wait_enter_up();
    destroy_form();
}

// FUNCTION: MENU 0x4042b0
void mr_handle_anims(void *b, void *a1, void *a2, void *ab)
{
    blit_screen_rect(0, 1, 0, 0, display_width, display_height, 0);
    redraw_mouse(1);
    step_anim_a(a1);
    step_anim_a(a2);
    step_anim_b(b);
    handle_animated_buttons(ab);
    draw_garage_items(0);
    show_mouse(1);
    flip();
}

// FUNCTION: MENU 0x404330
void mr_create_form(int disable_buy)
{
    create_form(garage_form);
    focus_control(1);
    if (disable_buy)
        disable_control(0);
    else
        enable_control(0);
}

// FUNCTION: MENU 0x404370
int mr_hit_test_item()
{
    long x, y;
    int buttons;
    get_mouse_pos(&x, &y, &buttons);
    for (int i = 0; i < 6; i++) {
        if (point_in_rect(garage_items[i].x, garage_items[i].y, 133, 109, x, y))
            return i;
    }
    return -1;
}

// FUNCTION: MENU 0x4043e0
void draw_garage_items(int force_clear)
{
    int w, h;
    if (garage_selected_item == -1)
        return;
    if (force_clear) {
        get_anim_size(35, &w, &h);
        stretch_blit(2, 1, 0, display_height - h, w, display_height, 186, 102, w + 186, h + 102, 0);
        return;
    }
    unsigned long now = timeGetTime();
    if ((int)(now - garage_bar_time) < 50)
        return;
    garage_bar_time = now;
    get_anim_size(35, &w, &h);
    stretch_blit(2, 1, 0, display_height - h, w, display_height, 186, 102, w + 186, h + 102, 0);
    check_slot(__FILE__, 557, active_slot);
    int stats[4];
    calc_car_stats(stats, 4);
    int max_frames = anims[54].count;
    garage_bar_frame++;
    if (garage_bar_frame >= max_frames)
        garage_bar_frame = 0;
    for (int i = 0; i < 4; i++) {
        if (garage_items[garage_selected_item].deltas[i])
            draw_bar_delta(1, 186, 102, i, stats[i], garage_items[garage_selected_item].deltas[i], garage_bar_frame);
    }
}

// FUNCTION: MENU 0x404550
void mr_redraw_screen()
{
    blit_screen_rect(0, 1, 0, 0, display_width, display_height, 0);
    redraw_mouse(1);
    draw_garage_items(1);
    garage_selected_item = -1;
    draw_garage_info(1);
    show_mouse(1);
    flip();
}

// FUNCTION: MENU 0x4045b0
void select_garage_item(int item)
{
    if (item < 0 || item >= 6)
        fatal_error("%s (%d) Incorrect item nr:%d!", __FILE__, 632, item);
    if (item == 2) {
        if (!save_slots[check_slot(__FILE__, 638, active_slot)].upgrades[2]) {
            mr_redraw_screen();
            return;
        }
    } else {
        if (save_slots[check_slot(__FILE__, 648, active_slot)].upgrades[item]) {
            mr_redraw_screen();
            return;
        }
    }
    blit_screen_rect(0, 1, 0, 0, display_width, display_height, 0);
    redraw_mouse(1);
    draw_garage_items(1);
    int w, h;
    get_anim_size(35, &w, &h);
    stretch_blit(1, 2, 186, 102, w + 186, h + 102, 0, display_height - h, w, display_height, 0);
    garage_selected_item = item;
    draw_garage_info(1);
    show_mouse(1);
    flip();
}

extern char ja_btn_data_garage[];
extern char nee_btn_data_garage[];
// SYNTHETIC: MENU 0x404e70
// $E2
// SYNTHETIC: MENU 0x404e80
// $E1
Control ja_nee_form_garage[3] = {
    { (display_width - 401) / 2 + 26,  (display_height - 222) / 2 + 184, 1, ja_btn_data_garage,  1 },
    { (display_width - 401) / 2 + 216, (display_height - 222) / 2 + 184, 1, nee_btn_data_garage, 3 },
    { -1, -1, -1, 0, -1 },
};
