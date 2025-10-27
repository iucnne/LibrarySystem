#pragma once

#include "./Utility.h"
#include "./UtilityLog.h"
#include "./InterfaceUnique.h"
#include "./UtilityDatabase.h"

namespace lms
{
    class Item;

    class User : public InterfaceUnique, public Database
    {
    protected:
        void ImplementInterfaceUnique() override;

        std::string GetTableName() override;
        std::string GetDefaultTableName() override;

    public:
        User(const std::string &);
        ~User();

        UserRole GetRole();
        UserStatus GetStatus();

        void SetStatus(const UserStatus &);
        bool IsExist();

        Json GetHistory(Item *);
        Json GetReservedList();

        void AddBorrowingItem(Item *, const ClockPoint &, const ClockPoint &);
        void AddPaybackItem(Item *, const ClockPoint &);
        void AddExpiredItem(Item *, const ClockPoint &);
        void AddReservedItem(Item *, const ClockPoint &);
        void RemoveReservedItem(Item *);
    };
}