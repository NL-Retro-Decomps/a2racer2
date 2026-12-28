// m_nspeler.cpp: new player / save-slot selection menu screen.
#pragma auto_inline(off)

// FUNCTION: MENU 0x40d4b0
void trace(const char *fmt, ...);
// FUNCTION: MENU 0x406920
void wait_esc_up();
// FUNCTION: MENU 0x406950
void wait_enter_up();
// FUNCTION: MENU 0x411b00
void destroy_form();

void wait_vblank_or_input();
void draw_slot_row(int focus, int slot, int selected);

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
