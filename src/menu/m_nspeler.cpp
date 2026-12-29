// m_nspeler.cpp: new player / save-slot selection menu screen.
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
// FUNCTION: MENU 0x40a6e0
void calc_racer_total(int slot, char *name, int *total_time, int *car_out);
// FUNCTION: MENU 0x40b0f0
int check_slot(const char *file, int line, int slot);
// FUNCTION: MENU 0x40c320
void init_animated_header(void *h, int frame);
// FUNCTION: MENU 0x40c430
void init_animated_buttons(void *ab);
// FUNCTION: MENU 0x40e200
void copy_third_to_front();
// FUNCTION: MENU 0x40ecf0
void set_font(void *font);
// FUNCTION: MENU 0x40f670
int print_text(int surface, int x, int y, const char *fmt, ...);
// FUNCTION: MENU 0x410060
void mouse_hide();
// FUNCTION: MENU 0x4100c0
void mouse_show();
// FUNCTION: MENU 0x411b00
void destroy_form();

void wait_vblank_or_input();
void load_pcx(int focus, const char *name, int flags);
void add_animated_button(void *ab, int anim, int x0, int y0, int x1, int y1, int idx, int flags);
void clip_blit_centered(int focus, int img, int x, int y, int flags);
void draw_slot_row(int focus, int slot, int selected);

#pragma pack(push, 1)
struct SaveSlot {
    int f00;                 // +0x00 (0x43ec28)
    int order;               // +0x04 (0x43ec2c)
    char name[10];           // +0x08 (0x43ec30)
    int car;                 // +0x12 (0x43ec3a)
    int etappe;              // +0x16 (0x43ec3e)
    int f1a;                 // +0x1a (0x43ec42)
    int money;               // +0x1e (0x43ec46)
    char pad22[0x218 - 0x22];
};
#pragma pack(pop)
// GLOBAL: MENU 0x43ec28
extern SaveSlot save_slots[];
extern char font_carved[];

#pragma pack(push, 1)
struct ButtonDef {
    int anim;
    char pad04[9];
    const char *label;       // +0x0d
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
extern ButtonDef nspeler_btns[];
extern Control nspeler_form[];
extern char font_stdfont[];

// FUNCTION: MENU 0x407c70
void init_nspeler_anim_buttons(void *ab)
{
    init_animated_buttons(ab);
    add_animated_button(ab, nspeler_btns[0].anim, -100, nspeler_form[0].y, nspeler_form[0].x, nspeler_form[0].y, 0, (int)nspeler_btns[0].label);
    add_animated_button(ab, nspeler_btns[1].anim, -100, nspeler_form[1].y, nspeler_form[1].x, nspeler_form[1].y, 2, (int)nspeler_btns[1].label);
}

// FUNCTION: MENU 0x407cd0
void draw_all_slots(int focus, int selected)
{
    draw_slot_row(focus, 4, 0);
    draw_slot_row(focus, 5, 0);
    draw_slot_row(focus, 6, 0);
    draw_slot_row(focus, 7, 0);
    draw_slot_row(focus, 8, 0);
    draw_slot_row(focus, 9, 0);
    draw_slot_row(focus, 10, 0);
    draw_slot_row(focus, 11, 0);
    draw_slot_row(focus, 12, 0);
    if (selected < 4 || selected > 12)
        fatal_error("%s (%d) Incorrect selected slot! \nSelected slot was:%d", __FILE__, 93, selected);
    draw_slot_row(focus, selected, 1);
}

// FUNCTION: MENU 0x407d80
void msn_open_screen(int full, int selected, void *hdr, void *ab, int from_start)
{
    trace("Entry msn_open_screen\n");
    if (from_start)
        nspeler_btns[1].label = "Einde";
    else
        nspeler_btns[1].label = "Annuleren";
    if (full) {
        load_pcx(1, "newgame.pcx", 31);
        set_font(font_stdfont);
        print_text(1, 250, 74, "Naam       Auto     Geld    Etappe   Tijd");
        draw_all_slots(1, selected);
        mouse_hide();
        flip();
        mouse_show();
        init_nspeler_anim_buttons(ab);
        init_animated_header(hdr, 0);
    } else {
        copy_third_to_front();
        draw_all_slots(1, selected);
        mouse_hide();
        flip();
        mouse_show();
    }
}

// FUNCTION: MENU 0x407e50
void mnsp_close_screen()
{
    trace("mnsp_close_screen() , destroy form\n");
    wait_esc_up();
    wait_vblank_or_input();
    wait_enter_up();
    destroy_form();
}

// FUNCTION: MENU 0x407e80
void draw_slot_row(int focus, int ctrl_idx, int selected)
{
    int flag;
    int anims_arr[9] = { 37, 37, 37, 37, 37, 37, 37, 37, 37 };
    int slot = ctrl_idx - 4;
    if (slot < 0 || slot >= 9)
        fatal_error("%s(%d) Incorrect index: %d", __FILE__, 249, slot);
    int img = m_af_image(__FILE__, 253, anims_arr[slot], selected);
    mouse_hide();
    if (ctrl_idx < 4 || ctrl_idx > 12)
        fatal_error("%s(%d) Incorrect index: %d", __FILE__, 260, ctrl_idx);
    int x = nspeler_form[ctrl_idx].x;
    int y = nspeler_form[ctrl_idx].y;
    clip_blit_centered(focus, img, x, y, 2);
    if (save_slots[check_slot(__FILE__, 269, slot)].f00) {
        set_font(font_carved);
        print_text(focus, x + 14, y + 7, save_slots[check_slot(__FILE__, 272, slot)].name);
        print_text(focus, x + 185, y + 7, "%d", save_slots[check_slot(__FILE__, 273, slot)].money);
        if (save_slots[check_slot(__FILE__, 276, slot)].etappe >= 7)
            print_text(focus, x + 275, y + 7, "-");
        else
            print_text(focus, x + 275, y + 7, "%d", save_slots[check_slot(__FILE__, 282, slot)].etappe + 1);
        int total_time;
        calc_racer_total(slot, save_slots[check_slot(__FILE__, 286, slot)].name, &total_time, &flag);
        print_text(focus, x + 324, y + 7, "%02d:%02d", total_time / 60, total_time % 60);
        int car_img;
        if (selected)
            car_img = m_af_image(__FILE__, 293, 38, save_slots[check_slot(__FILE__, 293, slot)].car);
        else
            car_img = m_af_image(__FILE__, 297, 39, save_slots[check_slot(__FILE__, 297, slot)].car);
        clip_blit_centered(focus, car_img, x + 140, y + 13, 0);
    }
    mouse_show();
}

// FUNCTION: MENU 0x408180
void mnsp_select_slot(int focus, int old_slot, int new_slot)
{
    if (old_slot != new_slot)
        draw_slot_row(focus, old_slot, 0);
    draw_slot_row(focus, new_slot, 1);
}

// FUNCTION: MENU 0x4025a0
int ja_nee_req(const char *msg, const char *title);
// FUNCTION: MENU 0x403590
void mbed_handle_anims(void *a, void *ab);
// FUNCTION: MENU 0x405f10
int run_kopen_menu(int arg);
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
// FUNCTION: MENU 0x40a490
int run_nsp_req(char *out, int max_len, const char *title);
// FUNCTION: MENU 0x40a6a0
int count_used_slots();
// FUNCTION: MENU 0x40b710
int find_newest_slot();
// FUNCTION: MENU 0x40b7f0
void delete_slot(int slot);
// FUNCTION: MENU 0x40b820
void touch_slot(int slot);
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
// FUNCTION: MENU 0x411ba0
void create_form(void *form);
// FUNCTION: MENU 0x4130b0
int handle_messages_2();
void blit_screen_rect(int dst, int src, int x, int y, int w, int h, int flags);
int is_key_down(int key);
void free_sound_buffer(int *buf);

extern int active_slot;
extern int display_width;
extern int display_height;
extern int menu_music_buf;
// GLOBAL: MENU 0x43e7d4
extern int is_new_player;
extern char nsp_help[];

struct AnimHeader {
    char pad[0x3c];
};
struct AnimButtons {
    int count;
    int all_done;
    char pad[0x56c - 8];
};

// FUNCTION: MENU 0x4081b0
int run_nspeler_menu(int first_time)
{
    int sfx;
    int auto_new;
    int first_auto;
    int cancel;
    AnimHeader hdr;
    AnimButtons ab;
    int running = 1;
    int animating = 1;
    cancel = 0;
    sfx = -1;
    auto_new = 0;
    first_auto = 1;
    if (first_time)
        active_slot = -1;
    int sel = find_newest_slot() + 4;
    if (sel < 4 || sel > 12)
        fatal_error("%s (%d) Incorrect selected slot! \nSelected slot was:%d", __FILE__, 363, sel);
    msn_open_screen(1, sel, &hdr, &ab, first_time);
    handle_messages_2();
    while (running) {
        check_screenshot_key();
        mbed_handle_anims(&hdr, &ab);
        if (animating) {
            if (ab.all_done) {
                animating = 0;
                create_form(nspeler_form);
                focus_control(0);
                if (save_slots[check_slot(__FILE__, 392, sel - 4)].f00 && active_slot != sel - 4)
                    enable_control(3);
                else
                    disable_control(3);
                auto_new = (count_used_slots() == 0);
            } else {
                handle_mouse();
            }
        } else {
            int res = handle_menu_input();
            if (auto_new && first_auto) {
                res = 0;
                auto_new = 0;
                first_auto = 0;
            }
            switch (res) {
            case 0:
                play_sfx_buffer(&sfx, "klik.wav");
                free_sound_buffer(&sfx);
                if (!save_slots[check_slot(__FILE__, 465, sel - 4)].f00) {
                    mnsp_close_screen();
                    if (run_nsp_req(save_slots[check_slot(__FILE__, 471, sel - 4)].name, 8, "Nieuwe speler")) {
                        msn_open_screen(0, sel, &hdr, &ab, first_time);
                        animating = 1;
                    } else {
                        active_slot = sel - 4;
                        save_slots[check_slot(__FILE__, 484, sel - 4)].f00 = 1;
                        touch_slot(active_slot);
                        is_new_player = 1;
                        mnsp_close_screen();
                        running = !run_kopen_menu(1);
                        if (!running)
                            return 1;
                        msn_open_screen(1, sel, &hdr, &ab, first_time);
                        animating = 1;
                    }
                } else {
                    is_new_player = 0;
                    active_slot = sel - 4;
                    running = 0;
                }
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
                    play_help(nsp_help, 1);
                    set_sound_buffer_volume_raw(&menu_music_buf, old_vol);
                }
                mouse_on();
                break;
            case 3:
                if (save_slots[check_slot(__FILE__, 540, sel - 4)].f00 && active_slot != sel - 4) {
                    mnsp_close_screen();
                    if (ja_nee_req("Weet je zeker dat je dit spel wilt verwijderen?", "Verwijderen")) {
                        delete_slot(sel - 4);
                        sel = find_newest_slot() + 4;
                        if (sel < 4 || sel > 12)
                            fatal_error("%s (%d) get_last_slot failed! Slot index = %d", __FILE__, 553, sel - 4);
                    }
                    msn_open_screen(0, sel, &hdr, &ab, first_time);
                    animating = 1;
                }
                break;
            case 4:
            case 5:
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
                if (sel == res) {
                    if (!save_slots[check_slot(__FILE__, 577, sel - 4)].f00) {
                        mnsp_close_screen();
                        if (run_nsp_req(save_slots[check_slot(__FILE__, 583, sel - 4)].name, 8, "Nieuwe speler")) {
                            msn_open_screen(0, sel, &hdr, &ab, first_time);
                            animating = 1;
                        } else {
                            active_slot = sel - 4;
                            save_slots[check_slot(__FILE__, 597, sel - 4)].f00 = 1;
                            touch_slot(active_slot);
                            is_new_player = 1;
                            mnsp_close_screen();
                            running = !run_kopen_menu(1);
                            if (!running)
                                return 1;
                            msn_open_screen(1, sel, &hdr, &ab, first_time);
                            animating = 1;
                        }
                    } else {
                        running = 0;
                        active_slot = sel - 4;
                        is_new_player = 0;
                    }
                } else {
                    mnsp_select_slot(0, sel, res);
                    sel = res;
                    focus_control(0);
                    if (save_slots[check_slot(__FILE__, 639, res - 4)].f00 && active_slot != res - 4)
                        enable_control(3);
                    else
                        disable_control(3);
                }
                break;
            case 10000:
                focus_control(1);
            case 1:
                play_sfx_buffer(&sfx, "klik.wav");
                running = 0;
                cancel = 1;
                is_new_player = 0;
                free_sound_buffer(&sfx);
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
    mnsp_close_screen();
    return !cancel;
}

extern char ok_btn_data_nsp[];
extern char cancel_btn_data_nsp[];
extern char edit_box_data_nsp[];
extern char ja_btn_data_nsp[];
extern char nee_btn_data_nsp[];
// SYNTHETIC: MENU 0x408850
// $E2
// SYNTHETIC: MENU 0x408860
// $E1
Control nsp_req_form_nsp[4] = {
    { (display_width - 401) / 2 + 24,  (display_height - 222) / 2 + 183, 1, ok_btn_data_nsp,     1 },
    { (display_width - 401) / 2 + 214, (display_height - 222) / 2 + 183, 1, cancel_btn_data_nsp, 3 },
    { 280, 255, 7, edit_box_data_nsp, 1 },
    { -1, -1, -1, 0, -1 },
};
// SYNTHETIC: MENU 0x408960
// $E5
// SYNTHETIC: MENU 0x408970
// $E4
Control ja_nee_form_nsp[3] = {
    { (display_width - 401) / 2 + 26,  (display_height - 222) / 2 + 184, 1, ja_btn_data_nsp,  1 },
    { (display_width - 401) / 2 + 216, (display_height - 222) / 2 + 184, 1, nee_btn_data_nsp, 3 },
    { -1, -1, -1, 0, -1 },
};
