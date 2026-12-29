// m_bediening.cpp: controls / key-binding menu screen.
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
// FUNCTION: MENU 0x40bae0
void copy_screen_to_front();
// FUNCTION: MENU 0x40bb10
void show_mouse_and_flip();
// FUNCTION: MENU 0x410970
void handle_mouse();
extern "C" __declspec(dllimport) unsigned long __stdcall timeGetTime();
// FUNCTION: MENU 0x40b0c0
int check_key(const char *file, int line, int key);
// FUNCTION: MENU 0x40b0f0
int check_slot(const char *file, int line, int slot);
// FUNCTION: MENU 0x40c320
void init_animated_header(void *h, int frame);
// FUNCTION: MENU 0x40c430
void init_animated_buttons(void *ab);
// FUNCTION: MENU 0x40c890
void handle_animated_buttons(void *ab);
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
// FUNCTION: MENU 0x410830
void redraw_mouse(int focus);
// FUNCTION: MENU 0x4108c0
void show_mouse(int focus);
// FUNCTION: MENU 0x411b00
void destroy_form();
// FUNCTION: MENU 0x4130b0
int handle_messages_2();
int is_key_down(int key);

extern "C" __declspec(dllimport) int __cdecl wsprintfA(char *out, const char *fmt, ...);
struct Rect {
    long left, top, right, bottom;
};
// FUNCTION: MENU 0x40cfc0
void print_centered_text(int focus, Rect r, void *font, const char *text);
void draw_wrapped_text(int focus, int x, int y, int width, const char *text);
void load_pcx(int focus, const char *name, int flags);
// FUNCTION: MENU 0x402ba0
void draw_bediening_keyboard_panel(int focus, int enabled);
// FUNCTION: MENU 0x403390
void draw_bediening_keys(int focus, int dev);
void clip_blit_centered(int focus, int img, int x, int y, int flags);
void blit_screen_rect(int dst, int src, int x, int y, int w, int h, int flags);
void wait_vblank_or_input();
void add_animated_button(void *ab, int anim, int x0, int y0, int x1, int y1, int idx, int flags);
void step_anim_1(void *a);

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
extern ButtonDef bediening_btns[];
extern Control bediening_form[];
extern char font_stdfont[];

struct KeyName {
    int code;
    const char *name;
};
extern KeyName key_names[45];
extern int active_slot;

struct SliderDef {
    char raw[17];
};
struct SliderCtrl {
    int f[7];
};
void draw_slider(int focus, SliderDef def, SliderCtrl ctrl, int val);

extern SliderDef sens_slider_def;
extern SliderCtrl sens_ctrl;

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

#pragma pack(push, 1)
struct SaveSlot {
    char pad00[0x22];
    unsigned char device;    // +0x22 (0x43ec4a - 0x43ec28)
    char pad23[0x18];
    int keys[6];             // +0x3b (0x43ec63 - 0x43ec28)
    int sensitivity;         // +0x53 (0x43ec7b - 0x43ec28)
    char pad57[0x218 - 0x57];
};
#pragma pack(pop)
// GLOBAL: MENU 0x43ec28
extern SaveSlot save_slots[];

// FUNCTION: MENU 0x402750
void get_key_name(int code, char *out, int max_len)
{
    for (int i = 0; i < 45; i++) {
        if (key_names[i].code == code) {
            int len = strlen(key_names[i].name) + 1;
            if (len > max_len)
                fatal_error("%s (%d) Not enough memory for key string!", __FILE__, 60);
            strcpy(out, key_names[i].name);
        }
    }
}

// FUNCTION: MENU 0x4027c0
int poll_key_press()
{
    for (int i = 0; i < 45; i++) {
        if (is_key_down(27)) {
            do {
                handle_messages_2();
            } while (is_key_down(27));
            return 27;
        }
        if (is_key_down(key_names[i].code)) {
            do {
                handle_messages_2();
            } while (is_key_down(key_names[i].code));
            return key_names[i].code;
        }
    }
    return -1;
}

// FUNCTION: MENU 0x402990
void set_key(int index, int key)
{
    if (index < 0 || index >= 6)
        fatal_error("%s (%d) set_key: \nincorrect key index:%d, key was:%d", index, key);
    int k = check_key(__FILE__, 166, index);
    save_slots[check_slot(__FILE__, 166, active_slot)].keys[k] = key;
}

// FUNCTION: MENU 0x402a00
void show_key(int focus, int index, int key, int highlight)
{
    char name[10];
    int ys[6] = { 77, 108, 139, 170, 201, 232 };
    if (index < 0 || index >= 6)
        fatal_error("%s (%d) show_key: \nincorrect key index:%d, key was:%d", index, key);
    get_key_name(key, name, 10);
    int old_color = get_font_color();
    set_font(font_stdfont);
    if (highlight)
        set_font_color(58);
    else
        set_font_color(100);
    print_text(focus, 528, ys[index] + 100, name);
    set_font_color(old_color);
}

// FUNCTION: MENU 0x402840
void swap_keys(int idx1, int idx2)
{
    if (idx1 < 0 || idx1 >= 6)
        fatal_error("%s (%d) swap_keys: \nincorrect key index1:%d", idx1);
    if (idx2 < 0 || idx2 >= 6)
        fatal_error("%s (%d) swap_keys: \nincorrect key index2:%d", idx2);
    int tmp = save_slots[check_slot(__FILE__, 140, active_slot)].keys[check_key(__FILE__, 140, idx2)];
    save_slots[check_slot(__FILE__, 142, active_slot)].keys[check_key(__FILE__, 142, idx2)] =
        save_slots[check_slot(__FILE__, 142, active_slot)].keys[check_key(__FILE__, 142, idx1)];
    save_slots[check_slot(__FILE__, 144, active_slot)].keys[check_key(__FILE__, 144, idx1)] = tmp;
}

// FUNCTION: MENU 0x402ac0
void draw_instellen_btn(int focus, int frame)
{
    Rect r = { 426, 146, 605, 167 };
    set_font(font_stdfont);
    int old_color = get_font_color();
    if (frame != 2) {
        int max_frames = anims[18].count;
        if (frame < 0 || frame >= max_frames)
            fatal_error("%s (%d) Incorrect frame:%d", __FILE__, 248, frame);
        int img = m_af_image(__FILE__, 252, 18, frame);
        clip_blit_centered(focus, img, 426, 146, 2);
        set_font_color(63);
    } else {
        set_font_color(100);
    }
    print_centered_text(focus, r, font_stdfont, "Instellen");
    set_font_color(old_color);
}

// FUNCTION: MENU 0x402a00
void show_key(int focus, int index, int key, int highlight);

// FUNCTION: MENU 0x402ba0
void draw_bediening_keyboard_panel(int focus, int enabled)
{
    struct KeyPos {
        int x, y;
    };
    Rect r = { 425, 105, 605, 129 };
    KeyPos pos[6] = { { 10, 77 }, { 10, 108 }, { 10, 139 }, { 10, 170 }, { 10, 201 }, { 10, 232 } };
    const char *labels[6] = { "Links", "Rechts", "Gas", "Rem", "Turbo", "Handrem" };
    int img = m_af_image(__FILE__, 301, 16, !enabled);
    clip_blit_centered(focus, img, 417, 100, 2);
    set_font(font_stdfont);
    int old_color = get_font_color();
    if (enabled) {
        draw_instellen_btn(focus, 0);
        set_font_color(63);
    } else {
        draw_instellen_btn(focus, 2);
        set_font_color(100);
    }
    print_centered_text(focus, r, font_stdfont, "Toetsen");
    if (enabled)
        set_font_color(31);
    else
        set_font_color(100);
    for (int i = 0; i < 6; i++)
        print_text(focus, pos[i].x + 417, pos[i].y + 100, labels[i]);
    for (int j = 0; j < 6; j++)
        show_key(focus, j, save_slots[check_slot(__FILE__, 341, active_slot)].keys[check_key(__FILE__, 341, j)], enabled);
    set_font_color(old_color);
}

// FUNCTION: MENU 0x402d90
int get_possible_double_key(int index, int key)
{
    if (index < 0 || index >= 6)
        fatal_error("%s (%d) get_possible_double_key: \nincorrect key index:%d, key was:%d", index, key);
    for (int i = 0; i < 6; i++) {
        if (save_slots[check_slot(__FILE__, 371, active_slot)].keys[check_key(__FILE__, 371, i)] == key && i != index)
            return i;
    }
    return -1;
}

// FUNCTION: MENU 0x402e10
void draw_bediening_panel()
{
    int img = m_af_image(__FILE__, 394, 16, 0);
    clip_blit_centered(2, img, 417, 100, 2);
}

// FUNCTION: MENU 0x402e40
void copy_sensitivity_bg(int dst)
{
    blit_screen_rect(2, dst, 437, 373, 601, 413, 0);
}

// FUNCTION: MENU 0x402e70
void restore_key_background(int dst, int index)
{
    int ys[6] = { 77, 108, 139, 170, 201, 232 };
    if (index < 0 || index >= 6)
        fatal_error("%s (%d) restore_key_background: \nincorrect key index:%d", index);
    Rect r = { 527, ys[index] + 100 };
    blit_screen_rect(2, dst, r.left, r.top, r.left + 78, r.top + 18, 0);
}

// FUNCTION: MENU 0x402f00
void show_key_help_text(int focus, int index)
{
    const char *labels[6] = { "Links", "Rechts", "Gas", "Rem", "Turbo", "Handrem" };
    char buf[64];
    if (index < 0 || index >= 6)
        fatal_error("%s (%d) show_key_help_text: \nincorrect key index:%d", index);
    wsprintfA(buf, "%s%s", "Druk op een toets voor ", labels[index]);
    copy_sensitivity_bg(focus);
    draw_wrapped_text(focus, 438, 373, 163, buf);
}

// FUNCTION: MENU 0x402fa0
void configure_keys()
{
    int sfx = -1;
    SaveSlot backup = save_slots[active_slot];
    int idx = 0;
    int cancelled = 0;
    draw_bediening_panel();
    do {
        copy_screen_to_front();
        show_key_help_text(1, idx);
        if ((timeGetTime() / 200) & 1) {
            restore_key_background(1, idx);
        } else {
            show_key(1, idx, save_slots[check_slot(__FILE__, 527, active_slot)].keys[check_key(__FILE__, 527, idx)], 1);
        }
        int k = poll_key_press();
        if (k == 27) {
            save_slots[active_slot] = backup;
            draw_bediening_keyboard_panel(1, 1);
            cancelled = 1;
        } else if (k != -1) {
            int dup = get_possible_double_key(idx, k);
            if (dup == -1) {
                set_key(idx, k);
                restore_key_background(1, idx);
                show_key(1, idx, k, 1);
                idx++;
            } else if (dup < idx) {
                play_sfx_buffer(&sfx, "fout.wav");
            } else {
                swap_keys(dup, idx);
                restore_key_background(1, idx);
                restore_key_background(1, dup);
                show_key(1, dup, save_slots[check_slot(__FILE__, 579, active_slot)].keys[check_key(__FILE__, 579, dup)], 1);
                show_key(1, idx, save_slots[check_slot(__FILE__, 580, active_slot)].keys[check_key(__FILE__, 580, idx)], 1);
                idx++;
            }
        }
        show_mouse_and_flip();
        handle_messages_2();
        handle_mouse();
    } while (idx < 6 && !cancelled);
    copy_screen_to_front();
    copy_sensitivity_bg(1);
    show_mouse_and_flip();
}

// FUNCTION: MENU 0x403200
void init_bediening_anim_buttons(void *ab)
{
    init_animated_buttons(ab);
    add_animated_button(ab, bediening_btns[0].anim, -100, bediening_form[0].y, bediening_form[0].x, bediening_form[0].y, 0, bediening_btns[0].flags);
    add_animated_button(ab, bediening_btns[1].anim, -100, bediening_form[1].y, bediening_form[1].x, bediening_form[1].y, 2, bediening_btns[1].flags);
}

// FUNCTION: MENU 0x403260
void draw_sensitivity_ctrl(int focus, int enabled)
{
    Rect r = { 201, 347, 381, 371 };
    int img = m_af_image(__FILE__, 638, 17, !enabled);
    clip_blit_centered(focus, img, 193, 342, 2);
    set_font(font_stdfont);
    int old_color = get_font_color();
    if (enabled) {
        draw_slider(focus, sens_slider_def, sens_ctrl, save_slots[check_slot(__FILE__, 648, active_slot)].sensitivity);
        set_font_color(63);
    } else {
        set_font_color(100);
    }
    print_centered_text(focus, r, font_stdfont, "Gevoeligheid");
    set_font_color(old_color);
}

// FUNCTION: MENU 0x403390
void draw_bediening_keys(int focus, int dev)
{
    int anim_ids[4] = { 12, 13, 14, 15 };
    if (dev < 0 || dev >= 4)
        fatal_error("%s (%d) Incorrect control saved! control = %d.", __FILE__, 687, dev);
    for (int i = 0; i < 4; i++) {
        int x = bediening_form[i + 3].x;
        int y = bediening_form[i + 3].y;
        if (i == dev) {
            int img = m_af_image(__FILE__, 701, anim_ids[i], 1);
            clip_blit_centered(focus, img, x, y, 2);
        } else {
            int img = m_af_image(__FILE__, 707, anim_ids[i], 0);
            clip_blit_centered(focus, img, x, y, 2);
        }
    }
    draw_bediening_keyboard_panel(1, 0);
    draw_sensitivity_ctrl(1, 0);
    switch (dev) {
    case 0:
        draw_bediening_keyboard_panel(1, 1);
        break;
    case 2:
    case 3:
        draw_sensitivity_ctrl(1, 1);
        break;
    }
}

// FUNCTION: MENU 0x4034c0
void mbed_open_screen(void *hdr, void *ab, int dev)
{
    trace("Entry mbed_open_screen\n");
    load_pcx(1, "bedien.pcx", 31);
    draw_bediening_keys(1, dev);
    Rect r = { 201, 105, 381, 129 };
    print_centered_text(1, r, font_stdfont, "Besturing");
    mouse_hide();
    flip();
    mouse_show();
    init_bediening_anim_buttons(ab);
    init_animated_header(hdr, 4);
}

// FUNCTION: MENU 0x403560
void mbed_close_screen()
{
    trace("mbed_close_screen() , destroy form\n");
    wait_esc_up();
    wait_vblank_or_input();
    wait_enter_up();
    destroy_form();
}

// FUNCTION: MENU 0x403590
void mbed_handle_anims(void *a, void *ab)
{
    blit_screen_rect(0, 1, 0, 0, display_width, display_height, 0);
    redraw_mouse(1);
    step_anim_1(a);
    handle_animated_buttons(ab);
    show_mouse(1);
    flip();
}

// FUNCTION: MENU 0x409660
void check_screenshot_key();
// FUNCTION: MENU 0x409d00
int handle_menu_input();
// FUNCTION: MENU 0x409de0
int prev_button(int count);
// FUNCTION: MENU 0x409e00
int next_button(int count);
// FUNCTION: MENU 0x40a210
int set_sound_buffer_volume_raw(int *buf, int vol);
// FUNCTION: MENU 0x40a250
int get_sound_buffer_volume(int buf);
// FUNCTION: MENU 0x40b9c0
int handle_slider_drag(SliderCtrl ctrl, SliderDef def, int *sound_buf);
// FUNCTION: MENU 0x40fcb0
void play_help(void *entries, int backup_surf);
// FUNCTION: MENU 0x410120
void mouse_on();
// FUNCTION: MENU 0x410160
void mouse_off();
// FUNCTION: MENU 0x4102e0
void get_mouse_pos(int *x, int *y, int *btn);
// FUNCTION: MENU 0x410fe0
void enable_control(int idx);
// FUNCTION: MENU 0x411060
void disable_control(int idx);
// FUNCTION: MENU 0x4110f0
void focus_control(int idx);
// FUNCTION: MENU 0x411ba0
void create_form(void *form);
void free_sound_buffer(int *buf);
extern int menu_music_buf;
extern char bediening_help[];

struct AnimHeader {
    char pad[0x3c];
};
struct AnimButtons {
    int count;
    int all_done;
    char pad[0x56c - 8];
};

// FUNCTION: MENU 0x4035f0
int run_bediening_menu()
{
    int sfx;
    int mouse_btn;
    int animating;
    int cancel = 0;
    int my, mx;
    AnimHeader hdr;
    SaveSlot backup;
    AnimButtons ab;
    sfx = -1;
    int running = 1;
    animating = 1;
    backup = save_slots[active_slot];
    int dev = save_slots[check_slot(__FILE__, 846, active_slot)].device;
    mbed_open_screen(&hdr, &ab, dev);
    while (running) {
        check_screenshot_key();
        mbed_handle_anims(&hdr, &ab);
        if (animating) {
            if (ab.all_done) {
                animating = 0;
                create_form(bediening_form);
            } else {
                handle_mouse();
            }
        } else {
            int res = handle_menu_input();
            switch (res) {
            case 0:
                play_sfx_buffer(&sfx, "klik.wav");
                running = 0;
                free_sound_buffer(&sfx);
                break;
            case 10000:
                focus_control(1);
            case 1:
                play_sfx_buffer(&sfx, "klik.wav");
                running = 0;
                cancel = 1;
                free_sound_buffer(&sfx);
                break;
            case 2:
                while (is_key_down(1))
                    ;
                mouse_off();
                blit_screen_rect(0, 2, 0, 0, display_width, display_height, 0);
                play_sfx_buffer(&sfx, "klik.wav");
                free_sound_buffer(&sfx);
                {
                    int old_vol = get_sound_buffer_volume(menu_music_buf);
                    set_sound_buffer_volume_raw(&menu_music_buf, -2000);
                    play_help(bediening_help, 1);
                    set_sound_buffer_volume_raw(&menu_music_buf, old_vol);
                }
                mouse_on();
                break;
            case 3:
            case 4:
            case 5:
            case 6:
                dev = res - 3;
                copy_screen_to_front();
                draw_bediening_keys(1, dev);
                show_mouse_and_flip();
                save_slots[check_slot(__FILE__, 941, active_slot)].device = (unsigned char)dev;
                break;
            case 7:
                if (dev == 2 || dev == 3) {
                    int s = handle_slider_drag(sens_ctrl, sens_slider_def, &sfx);
                    save_slots[check_slot(__FILE__, 948, active_slot)].sensitivity = s;
                }
                break;
            case 8:
                if (dev == 0) {
                    copy_screen_to_front();
                    draw_instellen_btn(1, 1);
                    show_mouse_and_flip();
                    get_mouse_pos(&mx, &my, &mouse_btn);
                    while (mouse_btn & 1) {
                        get_mouse_pos(&mx, &my, &mouse_btn);
                        handle_messages_2();
                    }
                    copy_screen_to_front();
                    draw_instellen_btn(1, 0);
                    show_mouse_and_flip();
                    disable_control(0);
                    disable_control(1);
                    focus_control(2);
                    configure_keys();
                    enable_control(0);
                    enable_control(1);
                    focus_control(0);
                }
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
    }
    if (cancel)
        save_slots[active_slot] = backup;
    mbed_close_screen();
    return 0;
}
