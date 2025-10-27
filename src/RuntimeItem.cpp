#include "./RuntimeItem.h"
#include "./RuntimeUser.h"

namespace lms
{
    void Item::ImplementInterfaceUnique()
    {
    }

    std::string Item::GetDefaultTableName()
    {
        return std::string("item/default");
    }

    std::string Item::GetTableName()
    {
        return std::string("item/" + this->id);
    }

    Item::Item(const std::string &item_id)
    {
        this->id = item_id;

        Log::GetInstance().Append(std::string("建構 item_id: " + this->id));

        this->LoadData();
    }

    Item::~Item()
    {
        Log::GetInstance().Append(std::string("解構 item_id: " + this->id));

        this->WriteData();
    }

    ItemType Item::GetType()
    {
        return this->GetData()["type"];
    }

    ItemStatus Item::GetStatus()
    {
        return this->GetData()["status"];
    }

    void Item::SetStatus(const ItemStatus &status)
    {
        this->GetData()["status"] = status;
    }

    bool Item::IsExist()
    {
        return this->GetId() != "0";
    }

    Json Item::GetQueueList()
    {
        return this->GetData()["queue"]; // 讀取 queue 欄位。
    }

    void Item::EnqueueUser(User *user)
    {
        if (!this->IsExist())
        {
            return;
        }

        if (this->GetStatus() == ItemStatus::ENABLE)
        {
            this->SetStatus(ItemStatus::DISABLE);
        }

        this->GetData()["queue"].push_back(user->GetId());
    }

    void Item::DequeueUser(User *user)
    {
        if (!this->IsExist() || this->GetStatus() == ItemStatus::ENABLE)
        {
            return;
        }

        Json &queue = this->GetData()["queue"];

        if (queue[0] == user->GetId())
        {
            if (queue.size() > 1)
            {
                this->SetStatus(ItemStatus::RESERVED);
            }
            else
            {
                this->SetStatus(ItemStatus::ENABLE);
            }
        }

        queue.erase(std::remove(queue.begin(), queue.end(), user->GetId()), queue.end());
    }
}