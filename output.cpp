#include <iostream>

int main() {
    int x = 10;
    int y = 0;
    y = 5;
    std::cout << (x) << std::endl;
    std::cout << (y) << std::endl;
    if ((x > y)) {
            std::cout << (x) << std::endl;
    } else {
            std::cout << (y) << std::endl;
    }
    while ((y > 0)) {
            std::cout << (y) << std::endl;
            y = (y - 1);
    }
    int z = (x + (y * 2));
    std::cout << (z) << std::endl;
    return 0;
}
