// a2menu.cpp: top-level menu entry and cleanup.
#pragma auto_inline(off)

// FUNCTION: MENU 0x40d4b0
void trace(const char *fmt, ...);
// FUNCTION: MENU 0x410160
void mouse_off();
// FUNCTION: MENU 0x40e420
void clear_screen(int focus, int colour);
void clear_help_keys();
void init_a2menu();
int run_new_player_menu(int mode);
int run_main_menu(int mode);

// FUNCTION: MENU 0x4011c0
int exit_a2menu()
{
    trace("\tmouse_off\n");
    mouse_off();
    trace("\tClear_screen(), SCREEN, BUFFER_SCREEN and BACK_SCREEN\n");
    clear_screen(0, 0);
    clear_screen(2, 0);
    clear_screen(1, 0);
    trace("\tClear_help_keys()\n");
    clear_help_keys();
    return 0;
}

// FUNCTION: MENU 0x401220
int run_a2menu(int mode)
{
    trace("\n\n");
    trace("---------------------------------\n");
    trace("- *> DEBUG MESSAGES FOR MENU <* -\n");
    trace("---------------------------------\n");
    init_a2menu();
    if (mode && !run_new_player_menu(mode)) {
        exit_a2menu();
        return 255;
    }
    int result = run_main_menu(mode);
    exit_a2menu();
    trace("----------------------------------------\n");
    trace("- *> END OF DEBUG MESSAGES FOR MENU <* -\n");
    trace("----------------------------------------\n");
    trace("\n\n");
    return result;
}
