#include "./RuntimeUser.h"
#include "./RuntimeItem.h"

namespace lms
{
    void User::ImplementInterfaceUnique()
    {
    }

    std::string User::GetTableName()
    {
        return std::string("user/" + this->id);
    }

    std::string User::GetDefaultTableName()
    {
        return std::string("user/default");
    }

    User::User(const std::string &user_id)
    {
        this->id = user_id;

        Log::GetInstance().Append(std::string("建構 user_id: " + this->id));

        this->LoadData();
    }

    User::~User()
    {
        Log::GetInstance().Append(std::string("解構 user_id: " + this->id));

        this->WriteData();
    }

    UserRole User::GetRole()
    {
        return this->GetData()["role"];
    }

    UserStatus User::GetStatus()
    {
        return this->GetData()["status"];
    }

    void User::SetStatus(const UserStatus &status)
    {
        this->GetData()["status"] = status;
    }

    bool User::IsExist()
    {
        return this->GetId() != "0";
    }

    Json User::GetHistory(Item *item)
    {
        return this->GetData()["history"][item->GetId()];
    }

    Json User::GetReservedList()
    {
        return this->GetData()["reserved"];
    }

    void User::AddBorrowingItem(Item *item, const ClockPoint &begin_time_point, const ClockPoint &expiry_time_point)
    {
        this->GetData()["reserved"].erase(item->GetId());
        this->GetData()["borrowing"][item->GetId()] = GetTime(begin_time_point);
        this->GetData()["history"][item->GetId()].push_back({GetTime(begin_time_point), GetTime(expiry_time_point)});
    }

    void User::AddPaybackItem(Item *item, const ClockPoint &end_time_point)
    {
        this->GetData()["borrowing"].erase(item->GetId());
        this->GetData()["expired"].erase(item->GetId());
        this->GetData()["history"][item->GetId()].back().push_back(GetTime(end_time_point));

        if (this->GetStatus() == UserStatus::DISABLE && this->GetData()["expired"].size() == 0)
        {
            this->SetStatus(UserStatus::BANNED);
        }
    }

    void User::AddExpiredItem(Item *item, const ClockPoint &expiry_time_point)
    {
        this->GetData()["expired"][item->GetId()] = GetTime(expiry_time_point);

        this->SetStatus(UserStatus::DISABLE);
    }

    void User::AddReservedItem(Item *item, const ClockPoint &time_point)
    {
        this->GetData()["reserved"][item->GetId()] = GetTime(time_point);
    }

    void User::RemoveReservedItem(Item *item)
    {
        this->GetData()["reserved"].erase(item->GetId());
    }
}