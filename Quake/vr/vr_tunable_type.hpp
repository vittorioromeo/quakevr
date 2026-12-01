// vr_tunable_type.hpp -- a tuning constant's type (Tunable) and tunableValue, with no includes: what the generated
// tunables/vr_tunables_<area>.hpp need to name the constants (vr_tunables_api.hpp has the functions, vr_tunables.hpp
// every name).

#pragma once

namespace qvr
{

struct Tunable
{
    const char* name;
    const char* string;
    float       value;
};

// Q_atof's value of a decimal default, at compile time (its digits, then one division by 10 a decimal; the same float).
[[nodiscard]] constexpr float tunableValue(const char* s)
{
    double val  = 0.0;
    double sign = 1.0;
    if (*s == '-')
    {
        sign = -1.0;
        ++s;
    }
    int decimal = -1;
    int total   = 0;
    for (;; ++s)
    {
        if (*s == '.')
        {
            decimal = total;
            continue;
        }
        if (*s < '0' || *s > '9')
        {
            break;
        }
        val = val * 10 + (*s - '0');
        ++total;
    }
    if (decimal != -1)
    {
        for (; total > decimal; --total)
        {
            val /= 10;
        }
    }
    return static_cast<float>(val * sign);
}

} // namespace qvr
