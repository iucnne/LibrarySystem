#include "./Runtime.h"

// 0: 操作失敗。
// 1: 操作成功。
// 20000: 不存在的 item。
// 20001: item 已被借閱或保留。
// 20002: item 可借閱，不可被預約、歸還。
// 20003: item 不可被重複借閱
// 20004: item 不可被重複預約。
// 20005: item 尚未出借。
// 40000: 不存在的 user。
// 40001: user 被禁止借閱。

namespace lms
{
    Runtime &Runtime::GetInstance()
    {
        static Runtime instance;

        return instance;
    }

    Runtime::Runtime()
    {
        this->flag_run = this->Initialize();

        if (this->flag_run)
        {
            Log::GetInstance().Append("系統開始運行。");
        }
        else
        {
            Log::GetInstance().Append("系統運行失敗。");
        }
    }

    Runtime::~Runtime()
    {
        Log::GetInstance().Append("系統開始關閉程序。");

        this->Inspect(); // 會間接調用 Runtime::ClearCache()。

        for (auto &archive : this->archive)
        {
            delete (archive.second);
        }

        Log::GetInstance().Append("系統結束關閉程序。");
    }

    bool Runtime::Initialize()
    {
        Log::GetInstance().Append("系統開始初始化。");

        this->archive["item_archived"] = new Archive("item_archived", ArchiveScheme::INFO);
        this->archive["item_borrowing"] = new Archive("item_borrowing", ArchiveScheme::TIMESTAMP);
        this->archive["item_reserved"] = new Archive("item_reserved", ArchiveScheme::TIMESTAMP);
        this->archive["user_banned"] = new Archive("user_banned", ArchiveScheme::TIMESTAMP);

        for (auto &archive : this->archive)
        {
            if (!archive.second->IsReady())
            {
                Log::GetInstance().Append("系統初始化失敗。");

                return false;
            }
        }

        this->Inspect();

        return true;
    }

    void Runtime::AddJsonPairIntoArchive(Archive *archive, const ClockPoint &time_point, InterfaceUnique *key, InterfaceUnique *value)
    {
        switch (archive->GetScheme())
        {
        case ArchiveScheme::TIMESTAMP:
        {
            archive->GetData()[GetTime(time_point)][key->GetId()] = value->GetId();

            break;
        }
        }
    }

    void Runtime::RemoveJsonPairFromArchive(Archive *archive, const ClockPoint &time_point, InterfaceUnique *key)
    {
        switch (archive->GetScheme())
        {
        case ArchiveScheme::TIMESTAMP:
        {
            archive->GetData()[GetTime(time_point)].erase(key->GetId());

            break;
        }
        }
    }

    void Runtime::ClearArchiveJsonPairs(Archive *archive, const ClockPoint &time_point)
    {
        switch (archive->GetScheme())
        {
        case ArchiveScheme::TIMESTAMP:
        {
            archive->GetData().erase(GetTime(time_point));

            break;
        }
        }
    }

    User *Runtime::GetUser(const std::string &user_id)
    {
        if (this->users.find(user_id) == this->users.end())
        {
            this->users[user_id] = new User(user_id);
        }

        return this->users[user_id];
    }

    Item *Runtime::GetItem(const std::string &item_id)
    {
        if (!this->archive["item_archived"]->GetData().contains(item_id))
        {
            Log::GetInstance().Append(std::string("嘗試讀取不存在的 item_id: " + item_id));

            return this->GetItem("0");
        }

        if (this->items.find(item_id) == this->items.end())
        {
            this->items[item_id] = new Item(item_id);
        }

        return this->items[item_id];
    }

    bool Runtime::IsRun()
    {
        return this->flag_run;
    }

    void Runtime::ClearCache()
    {
        for (auto &user : this->users)
        {
            delete (user.second);
        }

        for (auto &item : this->items)
        {
            delete (item.second);
        }

        this->users.clear();
        this->items.clear();
    }

    void Runtime::Inspect()
    {
        ClockPoint current_time_point;
        ClockPoint last_inspect_time_point;

        std::map<std::string, std::vector<ClockPoint>> inspectors = {
            {"item_borrowing", {}},
            {"item_reserved", {}},
            {"user_banned", {}},
        };

        for (auto &inspector : inspectors)
        {
            current_time_point = GetCurrentTimePoint();
            last_inspect_time_point = GetTimePoint(this->archive[inspector.first]->GetData()["0"].get<std::string>());
            Log::GetInstance().Append(std::string("檢查 " + inspector.first + " 從: " + this->archive[inspector.first]->GetData()["0"].get<std::string>() + "。"));

            for (const auto &data : this->archive[inspector.first]->GetData().items())
            {
                ClockPoint expiry_time_point = GetTimePoint(data.key());

                if (data.key() == "0")
                {
                    continue;
                }
                else if (expiry_time_point < last_inspect_time_point)
                {
                    if (data.value().size() == 0)
                    {
                        inspector.second.push_back(expiry_time_point);
                    }

                    continue;
                }
                else if (expiry_time_point > current_time_point)
                {
                    this->archive[inspector.first]->GetData()["0"] = GetTime(expiry_time_point);

                    break;
                }
                else if (data.value().size() > 0)
                {
                    for (const auto &record : data.value().items())
                    {
                        if (inspector.first == "item_borrowing")
                        {
                            this->GetUser(record.value().get<std::string>())->AddExpiredItem(this->GetItem(record.key()), expiry_time_point);
                        }
                        else if (inspector.first == "item_reserved")
                        {
                            Lineup(this->GetItem(record.key()), expiry_time_point);

                            inspector.second.push_back(expiry_time_point);
                        }
                        else if (inspector.first == "user_banned")
                        {
                            if (this->GetUser(record.key())->GetStatus() == UserStatus::BANNED)
                            {
                                this->GetUser(record.key())->SetStatus(UserStatus::ENABLE);
                            }

                            inspector.second.push_back(expiry_time_point);
                        }
                    }
                }
                else
                {
                    inspector.second.push_back(expiry_time_point);
                }
            }

            Log::GetInstance().Append(std::string("檢查 " + inspector.first + " 至: " + this->archive[inspector.first]->GetData()["0"].get<std::string>() + "。"));
        }

        for (const auto &inspector : inspectors)
        {
            for (const auto &trash : inspector.second)
            {
                this->ClearArchiveJsonPairs(this->archive[inspector.first], trash);
            }
        }

        this->ClearCache();
    }

    void Runtime::Lineup(Item *item, const ClockPoint &end_time_point)
    {
        if (item->GetStatus() != ItemStatus::RESERVED)
        {
            return;
        }

        if (item->GetQueueList().size() > 0)
        {
            User *user = this->GetUser(item->GetQueueList()[0]);

            if (!user->GetReservedList().contains(item->GetId()))
            {
                item->DequeueUser(user);
                this->Lineup(item, end_time_point);
            }
            else if (user->GetStatus() != UserStatus::ENABLE)
            {
                item->DequeueUser(user);
                user->RemoveReservedItem(item);
                this->Lineup(item, end_time_point);
            }
            else if (user->GetReservedList()[item->GetId()] == "0")
            {
                user->AddReservedItem(item, end_time_point + TIME_DURATION_KEEP); // 更新保留時間。
                this->AddJsonPairIntoArchive(this->archive["item_reserved"], end_time_point + TIME_DURATION_KEEP, item, user);
            }
            else if (GetTimePoint(user->GetReservedList()[item->GetId()].get<std::string>()) == end_time_point)
            {
                item->DequeueUser(user);
                user->RemoveReservedItem(item);
            }
            else
            {
                return;
            }
        }
    }

    unsigned short Runtime::Borrow(User *user, Item *item)
    {
        if (!item->IsExist())
        {
            return 20000;
        }

        if (!user->IsExist())
        {
            return 40000;
        }

        if (user->GetStatus() != UserStatus::ENABLE)
        {
            return 40001;
        }

        ClockPoint begin_time_point = GetCurrentTimePoint();
        ClockPoint expiry_time_point = begin_time_point + TIME_DURATION_DUE;

        switch (item->GetStatus())
        {
        case ItemStatus::DISABLE:
        {
            if (item->GetQueueList().size() == 0)
            {
                return 0;
            }
            else if (item->GetQueueList()[0] == user->GetId())
            {
                return 20003;
            }
            else
            {
                return 20001;
            }
            break;
        }
        case ItemStatus::ENABLE:
        {
            item->EnqueueUser(user);
            user->AddBorrowingItem(item, begin_time_point, expiry_time_point);
            this->AddJsonPairIntoArchive(this->archive["item_borrowing"], expiry_time_point, item, user);

            return 1;
            break;
        }
        case ItemStatus::RESERVED:
        {
            if (item->GetQueueList()[0] != user->GetId())
            {
                return 20001;
            }

            this->RemoveJsonPairFromArchive(this->archive["item_reserved"], GetTimePoint(user->GetReservedList()[item->GetId()].get<std::string>()), item);

            item->SetStatus(ItemStatus::DISABLE);
            user->AddBorrowingItem(item, begin_time_point, expiry_time_point);
            this->AddJsonPairIntoArchive(this->archive["item_borrowing"], expiry_time_point, item, user);

            return 1;
            break;
        }
        }

        return 0;
    }

    unsigned short Runtime::Reserve(User *user, Item *item)
    {
        if (!item->IsExist())
        {
            return 20000;
        }

        if (!user->IsExist())
        {
            return 40000;
        }

        if (user->GetStatus() != UserStatus::ENABLE)
        {
            return 40001;
        }

        switch (item->GetStatus())
        {
        case ItemStatus::ENABLE:
        {
            return 20002;
            break;
        }
        case ItemStatus::DISABLE:
        case ItemStatus::RESERVED:
        {
            if (item->GetQueueList().size() == 0)
            {
                return 0;
            }
            else if (item->GetQueueList()[0] == user->GetId())
            {
                return 20003;
            }

            for (const auto &user_id : item->GetQueueList())
            {
                if (user_id == user->GetId())
                {
                    return 20004;
                }
            }

            item->EnqueueUser(user);
            user->AddReservedItem(item, GetTimePoint("0")); // 暫設保留時間。

            return 1;
            break;
        }
        }

        return 0;
    }

    unsigned short Runtime::Payback(Item *item)
    {
        if (!item->IsExist())
        {
            return 20000;
        }

        switch (item->GetStatus())
        {
        case ItemStatus::ENABLE:
        case ItemStatus::RESERVED:
        {
            return 20002;
            break;
        }
        case ItemStatus::DISABLE:
        {
            if (item->GetQueueList().size() == 0)
            {
                return 0;
            }

            User *borrower = this->GetUser(item->GetQueueList()[0]);

            ClockPoint expiry_time_point = GetTimePoint(borrower->GetHistory(item).back()[1].get<std::string>());
            ClockPoint end_time_point = GetCurrentTimePoint();

            item->DequeueUser(borrower);                    // 會順帶更新 ItemStatus。
            borrower->AddPaybackItem(item, end_time_point); // 會順帶更新 UserStatus。

            if (borrower->GetStatus() == UserStatus::BANNED)
            {
                AddJsonPairIntoArchive(this->archive["user_banned"], end_time_point + TIME_DURATION_BAN, borrower, item);
            }

            this->RemoveJsonPairFromArchive(this->archive["item_borrowing"], expiry_time_point, item);
            this->Lineup(item, end_time_point);

            return 1;
            break;
        }
        }

        return 0;
    }
}