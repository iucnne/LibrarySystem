#pragma once

#include "./Utility.h"
#include "./UtilityLog.h"
#include "./InterfaceUnique.h"
#include "./UtilityDatabase.h"

namespace lms
{
    class User;

    class Item : public InterfaceUnique, public Database
    {
    protected:
        void ImplementInterfaceUnique() override;

        std::string GetTableName() override;
        std::string GetDefaultTableName() override;

    public:
        Item(const std::string &);
        ~Item();

        ItemType GetType();
        ItemStatus GetStatus();

        void SetStatus(const ItemStatus &);
        bool IsExist();

        Json GetQueueList();

        void EnqueueUser(User *);
        void DequeueUser(User *);
    };
}