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
