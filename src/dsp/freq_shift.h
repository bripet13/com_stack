#pragma once

#include <complex>

namespace dsp {


class FrequencyShift {

public:
    FrequencyShift(double sample_rate, double shift_frequency) noexcept;

    void process(
        const std::complex<float>* input,
        std::complex<float>* output,
        std::size_t count
    ) noexcept;

    void reset() noexcept;

private:
    static constexpr double kPi = 3.14159265358979323846;
    double phase_{0.0};
    double phase_increment_{0.0};

};


} // namespace dsp
