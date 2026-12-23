#include <cmath>
#include <complex>
#include <cstddef>

#include "freq_shift.h"

namespace dsp {


FrequencyShift::FrequencyShift(
    double sample_rate, 
    double shift_frequency
) noexcept :
    phase_increment_{-2.0 * kPi * shift_frequency / sample_rate}
{}

void FrequencyShift::process(
    const std::complex<float>* input,
    std::complex<float>* output,
    std::size_t count
) noexcept
{
    for (std::size_t i = 0U; i < count; ++i)
    {
        const std::complex<float> oscillator{
            static_cast<float>(std::cos(phase_)),
            static_cast<float>(std::sin(phase_))
        };

        output[i] = input[i] * oscillator;

        phase_ += phase_increment_;

        if (phase_ >= kPi)
        {
            phase_ -= 2.0 * kPi;
        }
        else if (phase_ < -kPi)
        {
            phase_ += 2.0 * kPi;
        }
    }
}

void FrequencyShift::reset() noexcept
{
    phase_ = 0.0;
}


} // namespace dsp 
