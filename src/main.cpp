#include <array>
#include <complex>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <filesystem>

// Local ----------------------
#include "dsp/decimator.h"
#include "dsp/freq_shift.h"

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

    constexpr std::size_t kBlockSize = 4096U;

    // Allocate some data
    std::array<float, 2U * kBlockSize> raw{};
    std::array<std::complex<float>, kBlockSize> iq{};
    std::array<std::complex<float>, kBlockSize> out{};

    stream.read(reinterpret_cast<char*>(raw.data()), static_cast<std::streamsize>(sizeof(raw)));

    const auto bytes_read = stream.gcount();
    if ((bytes_read < 0) ||
        (bytes_read % static_cast<std::streamsize>(2U * sizeof(float)) != 0))
    {
        return 2;
    }

    const std::size_t count = static_cast<std::size_t>(bytes_read) / (2U * sizeof(float));

    for (std::size_t i = 0U; i < count; ++i)
    {
        iq[i] = {raw[2U * i], raw[2U*i + 1U]};
    }
    // iq[0:count] is ready for DSP processing.
    // Assumes native little-endian IEEE-754 float32.

    
    // Freq shift down to baseband.
    dsp::FrequencyShift shifter{1e6, 100e3};

    shifter.process(
        iq.data(),
        out.data(),
        iq.size()
    );


    // Write count valid complex samples.
    // Assumes little-endian IEEE-754 float32 and
    // interleaved I/Q layout.

    std::ofstream output_file{
        "output_iq.cf32",
        std::ios::binary
    };

    output_file.write(
        reinterpret_cast<const char*>(out.data()),
        static_cast<std::streamsize>(
            count * sizeof(std::complex<float>))
    );

    std::cout << "Outed data at output_iq.cf32" << std::endl;



    // DEBUG: ...
    // std::cout << "HELLO SNEAKY SNEK WORLD!!" << std::endl;


    return 0;



    // LEARN: How do call function under the dsp namespace.
    // dsp::pdecm();




}