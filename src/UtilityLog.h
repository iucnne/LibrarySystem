#pragma once

#include "./Utility.h"

namespace lms
{
    // 單例模式，使用 Log::GetInstance().Append(...) 寫入。
    class Log
    {
    private:
        std::fstream file;
        std::string filename = GetTime(GetCurrentTimePoint(), std::string("%Y%m%d"));

        Log();
        Log(const Log &) = delete;
        Log &operator=(const Log &) = delete;

    public:
        ~Log();

        static Log &GetInstance();
        void Append(const std::string &text, const char &);
        void Append(const std::string &text);
    };
}