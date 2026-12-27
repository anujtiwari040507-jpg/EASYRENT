#include "application.h"
#include <iostream>
#include <string>

int main(int argc, char* argv[]) {
    // Optional automated demonstration mode
    if (argc > 1 && (std::string(argv[1]) == "--demo" || std::string(argv[1]) == "-d")) {
        std::cout << "============================================================\n";
        std::cout << "      EASYRENT - SYSTEM DEMONSTRATION & AUDIT SUITE         \n";
        std::cout << "============================================================\n";
        OOPDemonstration::runAll();
        return 0;
    }

    EasyRentApp app;
    app.run();

    return 0;
}
