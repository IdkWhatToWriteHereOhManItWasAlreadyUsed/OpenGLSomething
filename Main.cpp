
#include "core/Game.h"
#include <clocale>

#define BOJE_CHEL

int main()
{
    setlocale(LC_ALL, "rus");
    Game game;
    if (game.Initialise(1500, 1200))
        game.Run();
    game.Cleanup();

    return 0;
}
