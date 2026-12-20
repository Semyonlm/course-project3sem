#pragma once
#include <string>
#include <iostream>

namespace bookstore {

    class Genre {
    private:
        std::string m_name;
    public:
        explicit Genre(std::string_view name) : m_name{ name } {}
        [[nodiscard]] const std::string& GetName() const { return m_name; }
    };

}