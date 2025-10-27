#include "./UtilityJsonFile.h"

namespace lms
{
    JsonFile::JsonFile(const std::string &filename)
    {
        this->filepath = filename + ".json";
        this->flag_exist = this->LoadData();
    }

    JsonFile::~JsonFile()
    {
        if (this->file.is_open())
        {
            this->file.close();
        }
    }

    bool JsonFile::IsExist()
    {
        return this->flag_exist;
    }

    bool JsonFile::LoadData()
    {
        Log::GetInstance().Append(std::string("載入資料: " + this->filepath));

        this->file.open(this->filepath, std::ios::in);

        bool flag = false;

        if (this->file.is_open())
        {
            this->file >> this->data;

            Log::GetInstance().Append("載入成功。", 2);

            flag = true;
        }
        else
        {
            Log::GetInstance().Append("載入失敗。");

            flag = false;
        }

        this->file.close();

        return flag;
    }

    bool JsonFile::WriteData()
    {
        Log::GetInstance().Append(std::string("寫入資料: " + this->filepath));

        this->file.open(this->filepath, std::ios::out);

        bool flag = false;

        if (this->file.is_open())
        {
            this->file << std::setw(4) << this->data;

            Log::GetInstance().Append("寫入成功。", 2);

            flag = true;
        }
        else
        {
            Log::GetInstance().Append("寫入失敗。");

            flag = false;
        }

        this->file.close();

        return true;
    }

    bool JsonFile::SaveData()
    {
        Log::GetInstance().Append(std::string("儲存資料: " + this->filepath));

        return this->WriteData() && this->LoadData();
    }

    Json &JsonFile::GetData()
    {
        return this->data;
    }

    Json &JsonFile::Override(JsonFile *copy_from)
    {
        if (copy_from->IsExist())
        {
            this->data = copy_from->GetData();
            this->flag_exist = this->WriteData();
        }

        return this->data;
    }
}
