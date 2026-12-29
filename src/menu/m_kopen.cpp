// m_kopen.cpp: car buying menu screen.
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
// FUNCTION: MENU 0x40ecb0
int get_font_color();
// FUNCTION: MENU 0x40ecf0
void set_font(void *font);
// FUNCTION: MENU 0x40f4f0
void set_font_color(int color);
// FUNCTION: MENU 0x40f670
int print_text(int surface, int x, int y, const char *fmt, ...);
// FUNCTION: MENU 0x403a30
int check_item(const char *file, int line, int index);
// FUNCTION: MENU 0x403a60
int check_car(const char *file, int line, int index);
// FUNCTION: MENU 0x40b0f0
int check_slot(const char *file, int line, int slot);
// FUNCTION: MENU 0x409c80
int m_af_image(const char *file, int line, int anim, int frame);
// FUNCTION: MENU 0x40bd00
void init_anim_data(int x, int y, int anim, void *a, int bg_anim);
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
// FUNCTION: MENU 0x410060
void mouse_hide();
// FUNCTION: MENU 0x4100c0
void mouse_show();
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
// FUNCTION: MENU 0x40d040
void get_centered_text(Rect r, Rect *out, void *font, const char *text);
void load_pcx(int focus, const char *name, int flags);

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *out, const char *fmt, ...);
void init_anim_text(const char *text, int x, int y, int col1, int col2, void *at);
void add_animated_button(void *ab, int anim, int x0, int y0, int x1, int y1, int idx, int flags);
void blit_screen_rect(int dst, int src, int x, int y, int w, int h, int flags);
void clip_blit_centered(int focus, int img, int x, int y, int flags);
int calc_car_value(void *car);
void step_anim_0(void *a);
void step_anim_1(void *b);
void step_anim_2(void *c);
void wait_vblank_or_input();

extern int display_width;
extern int display_height;

struct CarAnim {
    int f[12]; // 0x30 bytes
};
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

extern ButtonDef kopen_btns[];
extern Control kopen_form[];
extern char font_stdfont[];

struct CarInfo {
    int f00;                 // +0x00 (0x42df50)
    int anim;                // +0x04 (0x42df54)
    char name[20];           // +0x08 (0x42df58)
    int stats[4];            // +0x1c (0x42df6c)
    int price;               // +0x2c (0x42df7c)
};
extern CarInfo car_infos[];

extern int active_slot;
#pragma pack(push, 1)
struct SaveSlot {
    char pad00[0x12];
    int car;                 // +0x12 (0x43ec3a - 0x43ec28)
    char pad16[0x08];
    int money;               // +0x1e (0x43ec46 - 0x43ec28)
    char pad22[0x01];
    int upgrades[6];         // +0x23 (0x43ec4b - 0x43ec28); upgrades[2] at +0x2b is damage
    char pad3b[0x218 - 0x3b];
};
#pragma pack(pop)
// GLOBAL: MENU 0x43ec28
extern SaveSlot save_slots[];

struct GarageItem {
    char pad00[0x4c];
    int prices[7];           // +0x4c (0x42b904 - 0x42b8b8)
    char pad68[0x78 - 0x68];
};
extern GarageItem garage_items[6];

// FUNCTION: MENU 0x405ac0
int calc_car_tradein_value(CarInfo *car)
{
    int val = car->price / 2;
    for (int i = 0; i < 6; i++) {
        if (i == 2) {
            val -= garage_items[check_item(__FILE__, 209, 2)].prices[check_car(__FILE__, 209, save_slots[check_slot(__FILE__, 209, active_slot)].car)] * save_slots[check_slot(__FILE__, 209, active_slot)].upgrades[2];
        } else {
            if (save_slots[check_slot(__FILE__, 215, active_slot)].upgrades[i]) {
                val += garage_items[check_item(__FILE__, 218, i)].prices[check_car(__FILE__, 218, save_slots[check_slot(__FILE__, 218, active_slot)].car)] / 2;
            }
        }
    }
    return val;
}

// FUNCTION: MENU 0x405880
void copy_other_car_anims(CarAnim *src, CarAnim *dst, int skip)
{
    int j = 0;
    for (int i = 0; i < 7; i++) {
        if (skip != i) {
            if (j >= 6)
                fatal_error("%s (%d) Animation exceeds array boundary! Index = %d", __FILE__, 75, j);
            dst[j] = src[i];
            j++;
        }
    }
}

// FUNCTION: MENU 0x4058f0
void init_kopen_anim_buttons(void *ab)
{
    init_animated_buttons(ab);
    add_animated_button(ab, kopen_btns[0].anim, -100, kopen_form[0].y, kopen_form[0].x, kopen_form[0].y, 0, kopen_btns[0].flags);
    add_animated_button(ab, kopen_btns[1].anim, -100, kopen_form[1].y, kopen_form[1].x, kopen_form[1].y, 2, kopen_btns[1].flags);
}

// FUNCTION: MENU 0x405950
void mk_handle_anims(void *a, void *b, void *ab, void *c)
{
    blit_screen_rect(0, 1, 0, 0, display_width, display_height, 0);
    redraw_mouse(1);
    step_anim_0(a);
    step_anim_1(b);
    handle_animated_buttons(ab);
    step_anim_2(c);
    show_mouse(1);
    flip();
}

// FUNCTION: MENU 0x4059c0
void start_new_car_text(CarInfo *car, void *at, int *step)
{
    char buf[256];
    trace("Entry start_new_car_text\n");
    if (*step >= 2)
        return;
    int img = m_af_image(__FILE__, 163, 27, 0);
    clip_blit_centered(1, img, 432, 276, 2);
    switch (*step) {
    case 0:
        wsprintfA(buf, "%s", car->name);
        init_anim_text(buf, 434, 278, 143, 133, at);
        break;
    case 1:
        wsprintfA(buf, "Prijs : Fl %d", car->price);
        init_anim_text(buf, 434, 290, 143, 133, at);
        break;
    }
    (*step)++;
}

// FUNCTION: MENU 0x405c20
void draw_kopen_car_info(int focus, CarInfo *car);

// FUNCTION: MENU 0x405cc0
void mk_open_screen(CarInfo *other_cars, int cur_car, int sel_idx, void *car_anim, void *hdr, void *at, void *ab, int *step)
{
    Rect r = { 301, 74, 401, 92 };
    Rect out;
    int stats[4];
    char buf[64];
    mouse_hide();
    load_pcx(1, "showroom.pcx", 31);
    set_font(font_stdfont);
    int old_color = get_font_color();
    wsprintfA(buf, "Fl %d", save_slots[check_slot(__FILE__, 297, active_slot)].money);
    get_centered_text(r, &out, font_stdfont, buf);
    set_font_color(31);
    print_text(1, 238, 76, "BUDGET");
    set_font_color(58);
    print_text(1, out.left, out.top, buf);
    set_font_color(old_color);
    calc_car_stats(stats, 4);
    draw_bar_panel(1, 186, 102, 35, stats, 4);
    draw_bar_panel(1, 186, 270, 36, car_infos[cur_car == 0].stats, 4);
    draw_kopen_car_info(1, &car_infos[cur_car]);
    flip();
    mouse_show();
    copy_other_car_anims((CarAnim *)car_infos, (CarAnim *)other_cars, cur_car);
    init_anim_data(432, 311, other_cars[sel_idx].anim, car_anim, 26);
    init_animated_header(hdr, 3);
    init_kopen_anim_buttons(ab);
    *step = 0;
    start_new_car_text(&other_cars[sel_idx], at, step);
}

// FUNCTION: MENU 0x405c20
void draw_kopen_car_info(int focus, CarInfo *car)
{
    int img = m_af_image(__FILE__, 241, car->anim, 5);
    clip_blit_centered(focus, img, 522, 199, 0);
    set_font(font_stdfont);
    int old_color = get_font_color();
    set_font_color(143);
    int val = calc_car_value(car);
    print_text(1, 437, 109, car->name);
    print_text(1, 437, 121, "Waarde : Fl %d", val);
    set_font_color(old_color);
}

// FUNCTION: MENU 0x405ed0
void mk_close_screen()
{
    trace("mk_close_screen() ,destroy form\n");
    wait_esc_up();
    wait_vblank_or_input();
    wait_enter_up();
    destroy_form();
}

// FUNCTION: MENU 0x405f00
void mk_create_form()
{
    create_form(kopen_form);
}

// FUNCTION: MENU 0x4025a0
int ja_nee_req(const char *msg, const char *title);
// FUNCTION: MENU 0x4046f0
int run_garage_menu(int arg);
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
// FUNCTION: MENU 0x40bc10
void set_anim_obj_f20(void *a, int val);
// FUNCTION: MENU 0x40be30
void scroll_special_animation(int anim1, int anim2, void *a, int dir);
// FUNCTION: MENU 0x40fcb0
void play_help(void *entries, int backup_surf);
// FUNCTION: MENU 0x410120
void mouse_on();
// FUNCTION: MENU 0x410160
void mouse_off();
// FUNCTION: MENU 0x410970
void handle_mouse();
// FUNCTION: MENU 0x410fe0
void enable_control(int idx);
// FUNCTION: MENU 0x411060
void disable_control(int idx);
// FUNCTION: MENU 0x4110f0
void focus_control(int idx);
int is_key_down(int key);
void free_sound_buffer(int *buf);

extern int menu_music_buf;
extern char kopen_help[];

struct CarAnimObj {
    char pad[0x24];
};
struct AnimHeader {
    char pad00[0x30];
    int done;
    char pad34[0x08];
};
struct AnimText {
    char pad00[0x124];
    int done;
};
struct AnimButtons {
    int count;
    int all_done;
    char pad[0x56c - 8];
};

// FUNCTION: MENU 0x405f10
int run_kopen_menu(int from_nsp)
{
    int sfx;
    int step;
    int animating;
    int running = 1;
    int cancel;
    CarAnimObj car_anim;
    AnimHeader hdr;
    CarInfo other_cars[6];
    AnimText at;
    char msg[128];
    SaveSlot backup;
    AnimButtons ab;
    animating = 1;
    int cur_sel = 0;
    backup = save_slots[active_slot];
    cancel = 0;
    sfx = -1;
    step = 0;
    int owned_car = save_slots[check_slot(__FILE__, 410, active_slot)].car;
    mk_open_screen(other_cars, owned_car, 0, &car_anim, &hdr, &at, &ab, &step);
    set_anim_obj_f20(&car_anim, other_cars[0].anim);
    while (running) {
        check_screenshot_key();
        mk_handle_anims(&car_anim, &hdr, &ab, &at);
        if (at.done)
            start_new_car_text(&other_cars[cur_sel], &at, &step);
        if (animating) {
            if (ab.all_done && hdr.done) {
                animating = 0;
                mk_create_form();
                if (cur_sel < 0 || cur_sel >= 6 || owned_car < 0 || owned_car >= 7)
                    fatal_error("%s (%d) Incorrect index! \nIndexes were: current_car:%d, owned_car:%d",
                                __FILE__, 443, cur_sel, owned_car);
                int diff = other_cars[cur_sel].price - calc_car_tradein_value(&car_infos[owned_car]);
                focus_control(0);
                if (save_slots[check_slot(__FILE__, 449, active_slot)].money < diff)
                    disable_control(3);
                else
                    enable_control(3);
            } else {
                handle_mouse();
            }
        } else {
            int res = handle_menu_input();
            switch (res) {
            case 0:
                play_sfx_buffer(&sfx, "klik.wav");
                free_sound_buffer(&sfx);
                if (from_nsp) {
                    mk_close_screen();
                    running = !run_garage_menu(1);
                    if (!running)
                        return 1;
                    mk_open_screen(other_cars, owned_car, cur_sel, &car_anim, &hdr, &at, &ab, &step);
                    animating = 1;
                } else {
                    running = 0;
                }
                break;
            case 5:
                while (is_key_down(1))
                    ;
                mouse_off();
                blit_screen_rect(0, 2, 0, 0, display_width, display_height, 0);
                play_sfx_buffer(&sfx, "klik.wav");
                free_sound_buffer(&sfx);
                {
                    int old_vol = get_sound_buffer_volume(menu_music_buf);
                    set_sound_buffer_volume_raw(&menu_music_buf, -2000);
                    play_help(kopen_help, 1);
                    set_sound_buffer_volume_raw(&menu_music_buf, old_vol);
                }
                mouse_on();
                break;
            case 3:
                if (cur_sel < 0 || cur_sel >= 6 || owned_car < 0 || owned_car >= 7)
                    fatal_error("%s (%d) Incorrect index! \nIndexes were: current_car:%d, owned_car:%d",
                                __FILE__, 544, cur_sel, owned_car);
                {
                    int diff = other_cars[cur_sel].price - calc_car_tradein_value(&car_infos[owned_car]);
                    if (save_slots[check_slot(__FILE__, 549, active_slot)].money >= diff) {
                        mk_close_screen();
                        if (diff > 0)
                            wsprintfA(msg, "Weet je zeker dat je je auto voor een %s wilt inruilen? \nInruilkosten: Fl %d\n(Budget: Fl %d)",
                                      other_cars[cur_sel].name, diff, save_slots[check_slot(__FILE__, 556, active_slot)].money);
                        else
                            wsprintfA(msg, "Weet je zeker dat je je auto voor een %s wilt inruilen? \nMeerwaarde: Fl %d\n(Budget: Fl %d)",
                                      other_cars[cur_sel].name, -diff, save_slots[check_slot(__FILE__, 560, active_slot)].money);
                        if (ja_nee_req(msg, "KOPEN")) {
                            owned_car = other_cars[cur_sel].f00;
                            save_slots[check_slot(__FILE__, 569, active_slot)].car = owned_car;
                            save_slots[check_slot(__FILE__, 571, active_slot)].money -= diff;
                            if (save_slots[check_slot(__FILE__, 573, active_slot)].money > 999999)
                                save_slots[check_slot(__FILE__, 575, active_slot)].money = 999999;
                            for (int i = 0; i < 6; i++)
                                save_slots[check_slot(__FILE__, 581, active_slot)].upgrades[i] = 0;
                        }
                        cur_sel = 0;
                        mk_open_screen(other_cars, owned_car, 0, &car_anim, &hdr, &at, &ab, &step);
                        animating = 1;
                    }
                }
                break;
            case 4:
                {
                    int next_sel = (cur_sel == 5) ? 0 : cur_sel + 1;
                    scroll_special_animation(other_cars[cur_sel].anim, other_cars[next_sel].anim, &car_anim, 1);
                    cur_sel = next_sel;
                    set_anim_obj_f20(&car_anim, other_cars[next_sel].anim);
                    blit_screen_rect(0, 1, 0, 0, display_width, display_height, 0);
                    redraw_mouse(1);
                    draw_bar_panel(1, 186, 270, 36, other_cars[next_sel].stats, 4);
                    step = 0;
                    start_new_car_text(&other_cars[next_sel], &at, &step);
                    show_mouse(1);
                    flip();
                    if (next_sel < 0 || next_sel >= 6 || owned_car < 0 || owned_car >= 7)
                        fatal_error("%s (%d) Incorrect index! \nIndexes were: current_car:%d, owned_car:%d",
                                    __FILE__, 626, next_sel, owned_car);
                    int diff = other_cars[next_sel].price - calc_car_tradein_value(&car_infos[owned_car]);
                    if (save_slots[check_slot(__FILE__, 630, active_slot)].money < diff)
                        disable_control(3);
                    else
                        enable_control(3);
                }
                break;
            case 2:
                {
                    int next_sel = (cur_sel == 0) ? 5 : cur_sel - 1;
                    scroll_special_animation(other_cars[next_sel].anim, other_cars[cur_sel].anim, &car_anim, 0);
                    cur_sel = next_sel;
                    set_anim_obj_f20(&car_anim, other_cars[next_sel].anim);
                    blit_screen_rect(0, 1, 0, 0, display_width, display_height, 0);
                    redraw_mouse(1);
                    draw_bar_panel(1, 186, 270, 36, other_cars[next_sel].stats, 4);
                    step = 0;
                    start_new_car_text(&other_cars[next_sel], &at, &step);
                    show_mouse(1);
                    flip();
                    if (next_sel < 0 || next_sel >= 6 || owned_car < 0 || owned_car >= 7)
                        fatal_error("%s (%d) Incorrect index! \nIndexes were: current_car:%d, owned_car:%d",
                                    __FILE__, 674, next_sel, owned_car);
                    int diff = other_cars[next_sel].price - calc_car_tradein_value(&car_infos[owned_car]);
                    if (save_slots[check_slot(__FILE__, 678, active_slot)].money < diff)
                        disable_control(3);
                    else
                        enable_control(3);
                }
                break;
            case 10000:
                focus_control(1);
            case 1:
                play_sfx_buffer(&sfx, "klik.wav");
                running = 0;
                cancel = 1;
                free_sound_buffer(&sfx);
                save_slots[active_slot] = backup;
                break;
            case 10002:
                play_sfx_buffer(&sfx, "click3.wav");
                focus_control(next_button(5));
                free_sound_buffer(&sfx);
                break;
            case 10001:
                play_sfx_buffer(&sfx, "click3.wav");
                focus_control(prev_button(5));
                free_sound_buffer(&sfx);
                break;
            }
        }
    }
    mk_close_screen();
    return !cancel;
}

extern char ja_btn_data_kopen[];
extern char nee_btn_data_kopen[];
// SYNTHETIC: MENU 0x406840
// $E2
// SYNTHETIC: MENU 0x406850
// $E1
Control ja_nee_form_kopen[3] = {
    { (display_width - 401) / 2 + 26,  (display_height - 222) / 2 + 184, 1, ja_btn_data_kopen,  1 },
    { (display_width - 401) / 2 + 216, (display_height - 222) / 2 + 184, 1, nee_btn_data_kopen, 3 },
    { -1, -1, -1, 0, -1 },
};
