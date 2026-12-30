/**
 * @file    Format.hpp
 * @brief   The names and the one number format the face needs.
 */

#ifndef FORMAT_HPP
#define FORMAT_HPP

#include <cstddef>
#include <cstdint>
#include <cstdio>

namespace Format
{

/// Indexed by std::tm::tm_wday (0 = Sunday).
inline constexpr const char* kDays[7] = {
    "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"
};

/// Indexed by std::tm::tm_mon (0 = January).
inline constexpr const char* kMonths[12] = {
    "Jan", "Feb", "Mar", "Apr", "May", "Jun",
    "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
};

/// Write @p value in decimal, comma-grouped, e.g. 20766 -> "20,766".
inline void grouped(char* buf, size_t size, uint32_t value)
{
    const unsigned long v = value;
    if (v >= 1000000UL) {
        std::snprintf(buf, size, "%lu,%03lu,%03lu",
                      v / 1000000UL, (v / 1000UL) % 1000UL, v % 1000UL);
    } else if (v >= 1000UL) {
        std::snprintf(buf, size, "%lu,%03lu", v / 1000UL, v % 1000UL);
    } else {
        std::snprintf(buf, size, "%lu", v);
    }
}

} // namespace Format

#endif // FORMAT_HPP
