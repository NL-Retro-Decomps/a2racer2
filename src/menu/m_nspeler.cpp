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
void draw_slot_row(int focus, int slot, int selected);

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

// FUNCTION: MENU 0x408180
void mnsp_select_slot(int focus, int old_slot, int new_slot)
{
    if (old_slot != new_slot)
        draw_slot_row(focus, old_slot, 0);
    draw_slot_row(focus, new_slot, 1);
}
