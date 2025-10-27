#include "./UtilityDatabase.h"

namespace lms
{
    Database::~Database()
    {
        delete (this->file);
    }

    bool Database::LoadData()
    {
        if (this->flag_ready)
        {
            delete (this->file);
        }

        this->file = new JsonFile(std::string(DB_LOCATION + this->GetTableName()));

        if (!this->file->IsExist())
        {
            JsonFile *default_file = new JsonFile(std::string(DB_LOCATION + this->GetDefaultTableName()));

            if (default_file->IsExist())
            {
                this->file->Override(default_file);
            }

            delete (default_file);
        }

        this->flag_ready = this->file->IsExist();

        if (!this->flag_ready)
        {
            delete (this->file);
        }

        return this->flag_ready;
    }

    bool Database::WriteData()
    {
        if (this->flag_ready)
        {
            this->flag_ready = this->file->SaveData();
        }

        return this->flag_ready;
    }

    Json &Database::GetData()
    {
        return this->file->GetData();
    }
}