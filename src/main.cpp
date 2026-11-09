#include <array>
#include <complex>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <filesystem>

// Local ----------------------
#include "dsp/decimator.h"

namespace fs = std::filesystem;

int main() {

    fs::path dir = fs::path("C:\\");
    auto fpath = dir / "Users" / "e40051623" / "OneDrive - RTX" / "projects" / "com_stack" / "gen_sig" / "out" / "test_iq.cf32"; 

    std::ifstream stream {fpath, std::ios::binary};

    if (!stream) {
        std::cout << "bad stream!!" << std::endl;
        std::cout << fpath << std::endl;
        return 1;
    } else {
        std::cout << fpath << std::endl;
    }



    // std::cout << "HELLO SNEAKY SNEK WORLD!!" << std::endl;

    return 0;
}