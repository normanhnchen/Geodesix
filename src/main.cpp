#include <iostream>
#include <stdexcept>
#include <cstdlib>

#include "main.hpp"
#include "app/app.hpp"

int main() {
    try {
        App app;
        app.init();
        app.run();
        app.terminate();
    } catch (const std::exception& e) {
        std::cerr << e.what() << std::endl;
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
