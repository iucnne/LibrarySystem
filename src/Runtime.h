#pragma once

#include "./Utility.h"
#include "./UtilityLog.h"
#include "./RuntimeArchive.h"
#include "./InterfaceUnique.h"
#include "./RuntimeUser.h"
#include "./RuntimeItem.h"

namespace lms
{
    class Runtime
    {
    private:
        bool flag_run = false;

        std::unordered_map<std::string, Archive *> archive;
        std::unordered_map<std::string, User *> users;
        std::unordered_map<std::string, Item *> items;

        Runtime();
        Runtime(const Runtime &) = delete;
        Runtime &operator=(const Runtime &) = delete;

        bool Initialize();

        void AddJsonPairIntoArchive(Archive *, const ClockPoint &, InterfaceUnique *, InterfaceUnique *);
        void RemoveJsonPairFromArchive(Archive *, const ClockPoint &, InterfaceUnique *);
        void ClearArchiveJsonPairs(Archive *, const ClockPoint &);

        void ClearCache();
        void Inspect();
        void Lineup(Item *, const ClockPoint &);

    public:
        ~Runtime();

        static Runtime &GetInstance();

        User *GetUser(const std::string &);
        Item *GetItem(const std::string &);

        bool IsRun();

        unsigned short Borrow(User *, Item *);
        unsigned short Reserve(User *, Item *);
        unsigned short Payback(Item *);
    };
}