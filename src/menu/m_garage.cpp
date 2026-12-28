// m_garage.cpp: garage/repairs menu screen.
#pragma auto_inline(off)

// FUNCTION: MENU 0x40d4b0
void trace(const char *fmt, ...);
// FUNCTION: MENU 0x40d6f0
void flip();
// FUNCTION: MENU 0x406920
void wait_esc_up();
// FUNCTION: MENU 0x406950
void wait_enter_up();
// FUNCTION: MENU 0x40bb20
int point_in_rect(int x, int y, int w, int h, int px, int py);
// FUNCTION: MENU 0x40c890
void handle_animated_buttons(void *ab);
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
void blit_screen_rect(int dst, int src, int x, int y, int w, int h, int flags);
void step_anim_a(void *a);
void step_anim_b(void *b);
void draw_garage_items(int mode);
void draw_garage_info(int focus);

extern int display_width;
extern int display_height;
extern char garage_form[];
extern int garage_selected_item;

struct GarageItem {
    int x, y;
    char pad08[0x78 - 8];
};
extern GarageItem garage_items[6];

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
