#pragma once

#include "./Utility.h"
#include "./UtilityLog.h"

namespace lms
{
    class JsonFile
    {
    private:
        bool flag_exist = false;

        std::fstream file;
        std::string filepath;
        Json data;

    protected:
        bool LoadData();
        bool WriteData();

    public:
        JsonFile(const std::string &);
        ~JsonFile();

        bool IsExist();
        bool SaveData();

        Json &GetData();            // 回傳參值，寫入、讀取 DB 檔。
        Json &Override(JsonFile *); // 引用另個 DB 檔來覆蓋。
    };
}