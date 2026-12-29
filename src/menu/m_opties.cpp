// m_opties.cpp: options menu screen and options.ras load/save.
#pragma auto_inline(off)

// FUNCTION: MENU 0x40d4b0
void trace(const char *fmt, ...);
// FUNCTION: MENU 0x40d650
void fatal_error(const char *fmt, ...);
// FUNCTION: MENU 0x40d6f0
void flip();
// FUNCTION: MENU 0x40ecb0
int get_font_color();
// FUNCTION: MENU 0x40ecf0
void set_font(void *font);
// FUNCTION: MENU 0x40f4f0
void set_font_color(int color);
// FUNCTION: MENU 0x40f670
int print_text(int surface, int x, int y, const char *fmt, ...);
// FUNCTION: MENU 0x40c320
void init_animated_header(void *h, int frame);
// FUNCTION: MENU 0x4012d0
int file_exists(const char *name);
// FUNCTION: MENU 0x401320
int read_file(void *buf, int size, const char *name);
// FUNCTION: MENU 0x4013d0
int write_file(void *buf, int size, const char *name);
// FUNCTION: MENU 0x409c80
int m_af_image(const char *file, int line, int anim, int frame);
// FUNCTION: MENU 0x40a0e0
void stop_sound_buffer(int *buf);
// FUNCTION: MENU 0x40a150
void set_sound_buffer_volume(int buf, int vol);
// FUNCTION: MENU 0x40a1c0
void play_music_buffer(int *buf, const char *name);
// FUNCTION: MENU 0x40c430
void init_animated_buttons(void *ab);
// FUNCTION: MENU 0x410060
void mouse_hide();
// FUNCTION: MENU 0x4100c0
void mouse_show();
// FUNCTION: MENU 0x411b00
void destroy_form();
void wait_esc_up();
void wait_vblank_or_input();
void wait_enter_up();
void add_animated_button(void *ab, int anim, int x0, int y0, int x1, int y1, int idx, int flags);
void clip_blit_centered(int focus, int img, int x, int y, int flags);

#pragma pack(push, 1)
struct Options {
    int sfx_on;              // +0x00
    int music_on;            // +0x04
    unsigned char sfx_vol;   // +0x08
    unsigned char music_vol; // +0x09
    int resolution;          // +0x0a
    int difficulty;          // +0x0e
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
#pragma pack(push, 1)
struct ButtonDef {
    int anim;                // +0x00
    char pad04[9];
    int flags;               // +0x0d
    char pad11[0x25 - 0x11];
};
#pragma pack(pop)

struct SliderDef {
    char raw[17];
};
struct SliderCtrl {
    int f[7];
};
struct Rect {
    long left, top, right, bottom;
};
// FUNCTION: MENU 0x40b880
void draw_slider(int focus, SliderDef def, SliderCtrl ctrl, int pct);
// FUNCTION: MENU 0x40cfc0
void print_centered_text(int focus, Rect r, void *font, const char *text);
void load_pcx(int focus, const char *name, int flags);

extern Options options;
extern float program_version;
extern char font_stdfont[];
extern SliderDef sfx_slider_def;
extern SliderDef music_slider_def;
extern SliderCtrl sfx_slider_ctrl;
extern SliderCtrl music_slider_ctrl;
extern ButtonDef opties_btns[];
extern Control opties_form[];

// FUNCTION: MENU 0x408b00
void init_options(Options *opt);

// FUNCTION: MENU 0x408a40
void load_options(Options *opt)
{
    trace("\n%s(%d): Entry load_options", __FILE__, 51);
    if (!file_exists("options.ras"))
        fatal_error("%s(%d): load_options():\n File %s does not exist. Loading aborted.\n", __FILE__, 56, "options.ras");
    if (read_file(opt, sizeof(Options), "options.ras"))
        init_options(opt);
}

// FUNCTION: MENU 0x408ab0
void save_options(Options *opt)
{
    trace("\n%s(%d): Entry save_options\n", __FILE__, 79);
    if (write_file(opt, sizeof(Options), "options.ras"))
        fatal_error("%s(%d): save_options():\n Failed writing %s.\n", __FILE__, 84, "options.ras");
}

// FUNCTION: MENU 0x408b00
void init_options(Options *opt)
{
    trace("\n%s(%d) Entry init_options", __FILE__, 101);
    if (!file_exists("options.ras")) {
        trace("\nCreating option file %s\n", "options.ras");
        opt->sfx_on = 1;
        opt->music_on = 1;
        opt->sfx_vol = 80;
        opt->music_vol = 80;
        opt->resolution = 0;
        opt->difficulty = 1;
        save_options(opt);
    } else
        load_options(opt);
}

// FUNCTION: MENU 0x408b70
void reload_options_music(int *music_buf, const char *music_name)
{
    Options old = options;
    load_options(&options);
    if (old.music_on != options.music_on) {
        if (!options.music_on)
            stop_sound_buffer(music_buf);
        else
            play_music_buffer(music_buf, music_name);
    }
    set_sound_buffer_volume(*music_buf, options.music_vol);
}

// FUNCTION: MENU 0x408c00
void init_opties_anim_buttons(void *ab)
{
    init_animated_buttons(ab);
    add_animated_button(ab, opties_btns[0].anim, -100, opties_form[0].y, opties_form[0].x, opties_form[0].y, 0, opties_btns[0].flags);
    add_animated_button(ab, opties_btns[1].anim, -100, opties_form[1].y, opties_form[1].x, opties_form[1].y, 2, opties_btns[1].flags);
}

// FUNCTION: MENU 0x408c60
void draw_opties_gfx_radio(int focus, int ctrl0, int ctrl1, int ctrl2, int res)
{
    if (res != 0 && res != 1 && res != 3)
        fatal_error("%s (%d) No graphics radio button selected! \nResolution was %d", __FILE__, 205, res);
    int img0 = m_af_image(__FILE__, 208, 45, res == 0);
    clip_blit_centered(focus, img0, opties_form[ctrl0].x, opties_form[ctrl0].y, 2);
    int img1 = m_af_image(__FILE__, 211, 45, res == 1);
    clip_blit_centered(focus, img1, opties_form[ctrl1].x, opties_form[ctrl1].y, 2);
    int img2 = m_af_image(__FILE__, 214, 44, res == 3);
    clip_blit_centered(focus, img2, opties_form[ctrl2].x, opties_form[ctrl2].y, 2);
}

// FUNCTION: MENU 0x408d70
void draw_opties_radio(int focus, int ctrl_a, int ctrl_b, int on)
{
    int img1 = m_af_image(__FILE__, 232, 44, !on);
    clip_blit_centered(focus, img1, opties_form[ctrl_a].x, opties_form[ctrl_a].y, 2);
    int img2 = m_af_image(__FILE__, 235, 44, on);
    clip_blit_centered(focus, img2, opties_form[ctrl_b].x, opties_form[ctrl_b].y, 2);
}

// FUNCTION: MENU 0x408e00
void draw_opties_toggle(int focus, int ctrl, int frame)
{
    mouse_hide();
    int img = m_af_image(__FILE__, 256, 46, frame);
    clip_blit_centered(focus, img, opties_form[ctrl].x, opties_form[ctrl].y, 2);
    mouse_show();
}

// FUNCTION: MENU 0x408e50
void mo_open_screen(void *hdr, void *ab, Options *opt)
{
    trace("Entry mo_open_screen()\n");
    load_pcx(1, "opties.pcx", 31);
    set_font(font_stdfont);
    int old_color = get_font_color();
    set_font_color(31);
    set_font(font_stdfont);
    print_text(1, 254, 112, "Geluidseffecten");
    print_text(1, 254, 183, "Muziek");
    print_text(1, 452, 329, "3D Kaart");
    print_text(1, 287, 312, "320 x 200");
    print_text(1, 287, 340, "640 x 480");
    print_text(1, 295, 434, "Makkelijk");
    print_text(1, 452, 434, "Moeilijk");
    Rect r1 = { 233, 74, 563, 99 };
    Rect r2 = { 234, 270, 564, 295 };
    Rect r3 = { 233, 393, 563, 418 };
    set_font_color(63);
    print_centered_text(1, r1, font_stdfont, "GELUID");
    print_centered_text(1, r2, font_stdfont, "GRAPHICS");
    print_centered_text(1, r3, font_stdfont, "Moeilijkheidsgraad");
    print_text(1, 600, 460, "v%0.2f", program_version);
    set_font_color(old_color);
    draw_slider(1, sfx_slider_def, sfx_slider_ctrl, opt->sfx_vol);
    draw_slider(1, music_slider_def, music_slider_ctrl, opt->music_vol);
    draw_opties_toggle(1, 5, opt->sfx_on);
    draw_opties_toggle(1, 6, opt->music_on);
    draw_opties_gfx_radio(1, 7, 8, 9, options.resolution);
    draw_opties_radio(1, 10, 11, options.difficulty);
    mouse_hide();
    flip();
    mouse_show();
    init_opties_anim_buttons(ab);
    init_animated_header(hdr, 5);
}

// FUNCTION: MENU 0x409160
void mo_close_screen()
{
    trace("mo_close_screen() ,destroy form\n");
    wait_esc_up();
    wait_vblank_or_input();
    wait_enter_up();
    destroy_form();
}

// FUNCTION: MENU 0x403590
void mbed_handle_anims(void *a, void *ab);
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
// FUNCTION: MENU 0x40b9c0
int handle_slider_drag(SliderCtrl ctrl, SliderDef def, int *sound_buf);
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
// FUNCTION: MENU 0x4195a0
void opties_loop_nop();

extern int display_width;
extern int display_height;
extern int menu_music_buf;
extern char opties_help[];

struct AnimHeader {
    char pad[0x3c];
};
struct AnimButtons {
    int count;
    int all_done;
    char pad[0x56c - 8];
};

// FUNCTION: MENU 0x409190
int run_opties_menu(int *music_buf, const char *music_name)
{
    int sfx;
    int running;
    int animating;
    int cancel;
    AnimHeader hdr;
    AnimButtons ab;
    running = 1;
    cancel = 0;
    sfx = -1;
    animating = 1;
    trace("\n%s(%d) : Entry menu_opties\n", __FILE__, 412);
    mo_open_screen(&hdr, &ab, &options);
    while (running) {
        check_screenshot_key();
        mbed_handle_anims(&hdr, &ab);
        if (animating) {
            if (ab.all_done) {
                animating = 0;
                create_form(opties_form);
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
                    play_help(opties_help, 1);
                    set_sound_buffer_volume_raw(&menu_music_buf, old_vol);
                }
                mouse_on();
                break;
            case 3:
                play_sfx_buffer(&sfx, "click3.wav");
                options.sfx_vol = (unsigned char)handle_slider_drag(sfx_slider_ctrl, sfx_slider_def, &sfx);
                break;
            case 4:
                options.music_vol = (unsigned char)handle_slider_drag(music_slider_ctrl, music_slider_def, music_buf);
                break;
            case 5:
                options.sfx_on = !options.sfx_on;
                draw_opties_toggle(0, 5, options.sfx_on);
                if (!options.sfx_on)
                    stop_sound_buffer(&sfx);
                else
                    play_sfx_buffer(&sfx, "click3.wav");
                break;
            case 6:
                options.music_on = !options.music_on;
                draw_opties_toggle(0, 6, options.music_on);
                if (!options.music_on)
                    stop_sound_buffer(music_buf);
                else
                    play_music_buffer(music_buf, music_name);
                break;
            case 7:
                mouse_hide();
                draw_opties_gfx_radio(0, 7, 8, 9, 0);
                options.resolution = 0;
                mouse_show();
                break;
            case 8:
                mouse_hide();
                draw_opties_gfx_radio(0, 7, 8, 9, 1);
                options.resolution = 1;
                mouse_show();
                break;
            case 9:
                mouse_hide();
                draw_opties_gfx_radio(0, 7, 8, 9, 3);
                options.resolution = 3;
                mouse_show();
                break;
            case 10:
                mouse_hide();
                draw_opties_radio(0, 10, 11, 0);
                options.difficulty = 0;
                mouse_show();
                break;
            case 11:
                mouse_hide();
                draw_opties_radio(0, 10, 11, 1);
                options.difficulty = 1;
                mouse_show();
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
        opties_loop_nop();
    }
    mo_close_screen();
    if (cancel)
        reload_options_music(music_buf, music_name);
    else
        save_options(&options);
    trace("\n%s(%d) : Exit menu_opties\n", __FILE__, 599);
    return 0;
}
