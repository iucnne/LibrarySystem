#pragma once

#include "./Utility.h"
#include "./UtilityLog.h"
#include "./UtilityJsonFile.h"

namespace lms
{
    class Archive
    {
        std::string name;
        ArchiveScheme scheme;

    protected:
        bool flag_ready = false;
        JsonFile *file;

    public:
        Archive(const std::string &, const ArchiveScheme &);
        ~Archive();

        bool IsReady();

        ArchiveScheme GetScheme();
        Json &GetData(); // 回傳參值，寫入、讀取 Archive 類型的 DB 檔。

        bool UpdateData();
    };
}