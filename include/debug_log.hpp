#pragma once
#include <fstream>

inline std::ofstream& canto_log() {
    static int count = 0;
    if(count > 5000){
        throw "Count stop";
    }
    static std::ofstream f("canto.log", std::ios::trunc);
    count++;
    return f;
}
#define CLOG(x) canto_log() << x << "\n"

