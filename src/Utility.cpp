#include "./Utility.h"

namespace lms
{
    ClockPoint GetCurrentTimePoint()
    {
        return Clock::now();
    }

    ClockPoint GetTimePoint(std::int64_t timestamp)
    {
        return ClockPoint(std::chrono::milliseconds(timestamp));
    }

    ClockPoint GetTimePoint(std::string timestamp)
    {
        return GetTimePoint(std::stoll(timestamp));
    }

    std::string FormatTime(const ClockPoint &time_point, const std::string &time_format)
    {
        std::time_t time = Clock::to_time_t(time_point);
        std::stringstream format;

        format << std::put_time(std::localtime(&time), time_format.c_str());

        return format.str();
    }

    std::string GetTime()
    {
        return std::to_string(std::chrono::duration_cast<std::chrono::milliseconds>(GetCurrentTimePoint().time_since_epoch()).count());
    }

    std::string GetTime(const std::string &time_format)
    {
        return FormatTime(GetCurrentTimePoint(), time_format);
    }

    std::string GetTime(const ClockPoint &time_point)
    {
        return std::to_string(std::chrono::duration_cast<std::chrono::milliseconds>(time_point.time_since_epoch()).count());
    }

    std::string GetTime(const ClockPoint &time_point, const std::string &time_format)
    {
        return FormatTime(time_point, time_format);
    }
}
