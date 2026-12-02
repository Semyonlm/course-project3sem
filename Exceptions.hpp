#pragma once
#include <stdexcept>
#include <string>

namespace bookstore {
    class OutOfStockException : public std::runtime_error {
    public:
        explicit OutOfStockException(std::string_view title)
            : std::runtime_error("Нет в наличии: " + std::string(title)) {}
    };

}