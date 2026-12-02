#pragma once
#include <string>
#include <string_view>
#include <memory>
#include <iostream>

namespace bookstore {
    class Author {
    public:
        std::string name;
        Author(std::string_view n) : name(n) { std::cout << "  [Author создан: " << name << "]\n"; }
        ~Author() { std::cout << "  [Author уничтожен: " << name << "]\n"; }
    };

    class BaseProduct {
    protected:

        [[nodiscard]] std::string Header() const {
            return "Товар #" + std::to_string(m_id) + ": \"" + m_title + "\" (Автор: " + m_author->name + ")";
        }

        std::shared_ptr<Author> m_author; 

    private:
        inline static int m_nextId = 1; 
        int m_id;
        std::string m_title;
        double m_price;

    public:
        BaseProduct(std::string_view title, std::shared_ptr<Author> author, double price);

        virtual ~BaseProduct() noexcept = default;
        BaseProduct(const BaseProduct&) = delete;
        BaseProduct& operator=(const BaseProduct&) = delete;
        BaseProduct(BaseProduct&&) noexcept = default;
        BaseProduct& operator=(BaseProduct&&) noexcept = default;

        [[nodiscard]] int GetId() const { return m_id; }
        [[nodiscard]] std::string_view GetTitle() const { return m_title; }
        [[nodiscard]] double GetPrice() const { return m_price; }

        [[nodiscard]] std::string GetKind() const { return "Базовый товар"; }

        [[nodiscard]] virtual std::string GetFormat() const = 0;
        [[nodiscard]] virtual std::string Describe() const = 0;
        [[nodiscard]] virtual std::unique_ptr<BaseProduct> Clone() const = 0;
    };

} // namespace bookstore