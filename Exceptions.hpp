#pragma once
#include <stdexcept>
#include <string>

namespace bookstore {

    class OutOfStockException : public std::runtime_error {
    public:
        explicit OutOfStockException(std::string_view title)
            : std::runtime_error("Нет в наличии: " + std::string(title)) {}
    };

    class BookNotFoundException : public std::runtime_error {
    public:
        explicit BookNotFoundException(std::string_view query)
            : std::runtime_error("Книга не найдена: " + std::string(query)) {}
    };

    class InvalidRatingException : public std::runtime_error {
    public:
        explicit InvalidRatingException(int rating)
            : std::runtime_error("Недопустимая оценка: " + std::to_string(rating)) {}
    };

}