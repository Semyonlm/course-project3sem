#pragma once
#include <string>
#include <iostream>

namespace bookstore {

    class Author {
    private:
        std::string m_name;
    public:
        explicit Author(std::string_view name) : m_name{ name } {
            std::cout << "  [Author создан: " << m_name << "]\n";
        }
        ~Author() {
            std::cout << "  [Author уничтожен: " << m_name << "]\n";
        }
        [[nodiscard]] const std::string& GetName() const { return m_name; }
    };

}