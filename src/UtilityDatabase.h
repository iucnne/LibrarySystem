#pragma once

#include "./Utility.h"
#include "./UtilityLog.h"
#include "./UtilityJsonFile.h"

namespace lms
{
    class Database
    {
    protected:
        bool flag_ready = false;
        JsonFile *file;

        bool LoadData();
        bool WriteData();

        Json &GetData(); // 限制只能於 class 內來寫入 DB。

        virtual std::string GetTableName() = 0;
        virtual std::string GetDefaultTableName() = 0;

    public:
        ~Database();
    };
}