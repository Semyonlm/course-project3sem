#pragma once
#include <string>
#include "Price.hpp"

namespace bookstore {

    struct Transaction {
        std::string readerName;
        std::string productTitle;
        int daysInCart; 
        bool completed; 
    };

}