#ifndef MENU_H
#define MENU_H

#include <string>
#include "Compressor.h"

class Menu {
private:
    Compressor engine;

    int readInt(int lo, int hi);
    std::string readPath(const std::string& prompt);

public:
    void run();
};

#endif