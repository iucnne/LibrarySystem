#include "./UtilityLog.h"

namespace lms
{
    Log &Log::GetInstance()
    {
        static Log instance;

        return instance;
    }

    Log::Log()
    {
        this->file.open("./log/" + this->filename + ".log", std::ios::app);
    }

    Log::~Log()
    {
        this->file.close();
    }

    void Log::Append(const std::string &text, const char &level)
    {
        if (LOG_LEVEL == level && this->file.is_open())
        {
            auto time_point = GetCurrentTimePoint();

            this->file << GetTime(time_point, std::string("%Y-%m-%d %H:%M:%S")) << std::endl;
            this->file << text << std::endl;
        }
    }

    void Log::Append(const std::string &text)
    {
        Append(text, 1);
    }
}