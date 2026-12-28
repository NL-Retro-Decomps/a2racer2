// main.cpp: menu application helpers and entry point.
#pragma auto_inline(off)

// FUNCTION: MENU 0x40d650
void fatal_error(const char *fmt, ...);
// FUNCTION: MENU 0x4110e0
int get_focused_control();
// FUNCTION: MENU 0x4130b0
int handle_messages_2();
int is_key_down(int key);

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
extern int track_count;

// FUNCTION: MENU 0x409c80
int m_af_image(const char *file, int line, int anim, int frame)
{
    int img = anims[anim].frames[frame].index;
    if (img < 0 || img > track_count)
        fatal_error("%s(%d), m_af_image ( %d, %d ) : Illegal index %d\n", file, line, anim, frame, img);
    return img;
}

// FUNCTION: MENU 0x409cd0
void wait_key_up(int key)
{
    while (is_key_down(key))
        handle_messages_2();
}

// FUNCTION: MENU 0x409de0
int prev_button(int count)
{
    return (get_focused_control() + count - 1) % count;
}

// FUNCTION: MENU 0x409e00
int next_button(int count)
{
    return (get_focused_control() + 1) % count;
}
