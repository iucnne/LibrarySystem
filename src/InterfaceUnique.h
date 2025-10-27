#pragma once

#include "./Utility.h"

namespace lms
{
    class InterfaceUnique
    {
    protected:
        std::string id;

        virtual void ImplementInterfaceUnique() = 0;

    public:
        std::string GetId();
    };
}