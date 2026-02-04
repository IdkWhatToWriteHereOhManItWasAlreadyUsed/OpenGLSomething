
#include "core/Game.h"
#include <clocale>

#if  defined (__APPLE__)
    #include <mach-o/dyld.h>
    #define BUF_SIZE 2048
#endif

int main()
{
    setlocale(LC_ALL, "rus");

    #if  defined (__APPLE__)
        uint32_t path_buf_size = BUF_SIZE;
        char path_buf[BUF_SIZE];
        _NSGetExecutablePath(path_buf, &path_buf_size);
    #endif

    Game game;
    if (game.Initialise(1500, 1200))
        game.Run();
    game.Cleanup();

    return 0;
}