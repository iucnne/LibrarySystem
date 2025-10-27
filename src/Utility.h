#pragma once

#include <iostream>
#include <fstream>
#include <chrono>
#include <ctime>

#include <vector>
#include <map>
#include <unordered_map>
#include <string>
#include <cstdint>

#include "../lib/nlohmann/json.hpp"

#define LOG_LEVEL 1 // Log 紀錄等級。

#define DB_LOCATION "db/" // DB 路徑。

#define TIME_DURATION_KEEP std::chrono::hours(24 * 10) // item 保留時間長度。
#define TIME_DURATION_DUE std::chrono::hours(24 * 20)  // item 借閱時間長度。
#define TIME_DURATION_BAN std::chrono::hours(24 * 30)  // user 懲罰時間長度。

namespace lms
{
    using Clock = std::chrono::high_resolution_clock;
    using ClockPoint = std::chrono::high_resolution_clock::time_point;
    using Json = nlohmann::json;

    enum class ArchiveScheme
    {
        INFO,
        TIMESTAMP,
    };

    enum class UserStatus
    {
        DISABLE,
        ENABLE,
        BANNED,
    };

    enum class ItemStatus
    {
        DISABLE,
        ENABLE,
        RESERVED,
    };

    enum class UserRole
    {
        ADMIN,
        LIBRARIAN,
        READER,
        GUEST,
    };

    enum class ItemType
    {
        BOOK,
        CD,
    };

    ClockPoint GetCurrentTimePoint();

    ClockPoint GetTimePoint(std::int64_t timestamp);

    ClockPoint GetTimePoint(std::string timestamp);

    std::string FormatTime(const ClockPoint &, const std::string &);

    std::string GetTime();

    std::string GetTime(const std::string &);

    std::string GetTime(const ClockPoint &);

    std::string GetTime(const ClockPoint &, const std::string &);

    template <typename Duration>
    std::string GetTime(const ClockPoint &time_point, Duration adjustment)
    {
        return std::chrono::duration_cast<std::chrono::milliseconds>((time_point + adjustment).time_since_epoch()).count();
    }

    template <typename Duration>
    std::string GetTime(const ClockPoint &time_point, Duration adjustment, const std::string &time_format)
    {
        return FormatTime(time_point + adjustment, time_format);
    }
}
