#include "Game.h"

#include <iostream>

int main() {
    Game game;
    if (!game.Initialize()) {
        std::cerr << "初始化失败，无法创建双缓冲控制台。" << std::endl;
        return 1;
    }

    game.Run();
    return 0;
}
