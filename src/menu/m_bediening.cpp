// m_bediening.cpp: controls / key-binding menu screen.
#include <string.h>

#pragma auto_inline(off)

// FUNCTION: MENU 0x40d4b0
void trace(const char *fmt, ...);
// FUNCTION: MENU 0x40d650
void fatal_error(const char *fmt, ...);
// FUNCTION: MENU 0x406920
void wait_esc_up();
// FUNCTION: MENU 0x406950
void wait_enter_up();
// FUNCTION: MENU 0x409c80
int m_af_image(const char *file, int line, int anim, int frame);
// FUNCTION: MENU 0x40b0c0
int check_key(const char *file, int line, int key);
// FUNCTION: MENU 0x40b0f0
int check_slot(const char *file, int line, int slot);
// FUNCTION: MENU 0x411b00
void destroy_form();

void clip_blit_centered(int focus, int img, int x, int y, int flags);
void blit_screen_rect(int dst, int src, int x, int y, int w, int h, int flags);
void wait_vblank_or_input();

struct KeyName {
    int code;
    const char *name;
};
extern KeyName key_names[45];
extern int active_slot;

#pragma pack(push, 1)
struct SaveSlot {
    char pad00[0x3b];
    int keys[6];             // +0x3b (0x43ec63 - 0x43ec28)
    char pad53[0x218 - 0x53];
};
#pragma pack(pop)
// GLOBAL: MENU 0x43ec28
extern SaveSlot save_slots[];

// FUNCTION: MENU 0x402750
void get_key_name(int code, char *out, int max_len)
{
    for (int i = 0; i < 45; i++) {
        if (key_names[i].code == code) {
            if ((int)strlen(key_names[i].name) + 1 > max_len)
                fatal_error("%s (%d) Not enough memory for key string!", __FILE__, 60);
            strcpy(out, key_names[i].name);
        }
    }
}

// FUNCTION: MENU 0x402990
void set_key(int index, int key)
{
    if (index < 0 || index >= 6)
        fatal_error("%s (%d) set_key: \nincorrect key index:%d, key was:%d", index, key);
    save_slots[check_slot(__FILE__, 166, active_slot)].keys[check_key(__FILE__, 166, index)] = key;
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

// FUNCTION: MENU 0x403560
void mbed_close_screen()
{
    trace("mbed_close_screen() , destroy form\n");
    wait_esc_up();
    wait_vblank_or_input();
    wait_enter_up();
    destroy_form();
}
