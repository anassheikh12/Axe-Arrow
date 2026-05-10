#include "GameEngine.h"
#include <iostream>

int main()
{
    std::cout << "=== RPG Battle Game ===" << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "  WASD / Arrow Keys - Move Hero" << std::endl;
    std::cout << "  SPACE - Hero Attack" << std::endl;
    std::cout << "  ENTER - Enemy Attack (turn-based)" << std::endl;
    std::cout << "  ESC - Return to Menu / Exit" << std::endl;
    std::cout << std::endl;
    
    try
    {
        GameEngine engine;
        engine.run();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Fatal Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}