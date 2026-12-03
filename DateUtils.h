#ifndef DATE_UTILS_H
#define DATE_UTILS_H

#include <ctime>
#include <iomanip>
#include <sstream>
#include <string>

namespace DateUtils {
inline std::tm parseDate(const std::string& date) {
    std::tm value{};
    std::istringstream input(date);
    input >> std::get_time(&value, "%Y-%m-%d");
    if (input.fail()) return {};
    value.tm_hour = 12;
    value.tm_isdst = -1;
    return value;
}

inline std::string formatDate(const std::tm& value) {
    std::ostringstream output;
    output << std::put_time(&value, "%Y-%m-%d");
    return output.str();
}

inline std::string today() {
    std::time_t now = std::time(nullptr);
    std::tm local{};
#ifdef _WIN32
    localtime_s(&local, &now);
#else
    localtime_r(&now, &local);
#endif
    return formatDate(local);
}

inline std::string addDays(const std::string& date, int days) {
    std::tm value = parseDate(date);
    std::time_t stamp = std::mktime(&value);
    if (stamp == static_cast<std::time_t>(-1)) return date;
    stamp += static_cast<std::time_t>(days) * 24 * 60 * 60;
#ifdef _WIN32
    localtime_s(&value, &stamp);
#else
    localtime_r(&stamp, &value);
#endif
    return formatDate(value);
}

inline int daysBetween(const std::string& from, const std::string& to) {
    std::tm a = parseDate(from);
    std::tm b = parseDate(to);
    std::time_t ta = std::mktime(&a);
    std::time_t tb = std::mktime(&b);
    if (ta == static_cast<std::time_t>(-1) || tb == static_cast<std::time_t>(-1)) return 0;
    double difference = std::difftime(tb, ta) / (24.0 * 60.0 * 60.0);
    return static_cast<int>(difference);
}
}
#endif
