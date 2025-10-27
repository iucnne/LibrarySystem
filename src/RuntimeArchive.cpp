#include "./RuntimeArchive.h"

namespace lms
{
    Archive::Archive(const std::string &archive_name, const ArchiveScheme &archive_scheme)
    {
        this->name = archive_name;
        this->scheme = archive_scheme;

        this->file = new JsonFile(std::move(std::string(DB_LOCATION) + "list/" + this->name));
        this->flag_ready = this->file->IsExist();
    }

    Archive::~Archive()
    {
        Log::GetInstance().Append(std::string("複寫 archive_name: " + this->name));

        this->UpdateData();

        delete (this->file);
    }

    bool Archive::IsReady()
    {
        return this->flag_ready;
    }

    ArchiveScheme Archive::GetScheme()
    {
        return this->scheme;
    }

    bool Archive::UpdateData()
    {
        if (this->flag_ready)
        {
            this->flag_ready = this->file->SaveData();
        }

        return this->flag_ready;
    }

    Json &Archive::GetData()
    {
        return this->file->GetData();
    }
}