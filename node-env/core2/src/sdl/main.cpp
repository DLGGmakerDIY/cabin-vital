/**
 * SDL 桌面模拟入口（仅 PC native 编译）
 */
#ifdef NATIVE_SDL

#include <SDL.h>

void setup(void);
void loop(void);

int main(int, char **)
{
    setup();
    for (;;) {
        loop();
    }
    return 0;
}

#endif /* NATIVE_SDL */
