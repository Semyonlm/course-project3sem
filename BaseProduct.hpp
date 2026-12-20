#pragma once
#include <string>
#include <string_view>
#include <memory>
#include <iostream>
#include "Price.hpp"
#include "Author.hpp"
#include "Genre.hpp"

namespace bookstore {

    class BaseProduct {
    private:
        inline static int m_nextId = 1;
        int m_id;
        std::string m_title;
        Price m_price;
        bool m_available{ true };

    protected:
        std::shared_ptr<Author> m_author;
        std::shared_ptr<Genre> m_genre;

        [[nodiscard]] std::string Header() const {
            return "Товар #" + std::to_string(m_id) + ": \"" + m_title + "\"";
        }
    protected:
        BaseProduct(const BaseProduct&) = default;
        BaseProduct& operator=(const BaseProduct&) = default;
    public:
        BaseProduct(std::string_view title,
            std::shared_ptr<Author> author,
            std::shared_ptr<Genre> genre,
            Price price);
        virtual ~BaseProduct() noexcept = default;
        BaseProduct(BaseProduct&&) noexcept = default;
        BaseProduct& operator=(BaseProduct&&) noexcept = default;

        [[nodiscard]] int GetId() const { return m_id; }
        [[nodiscard]] const std::string& GetTitle() const { return m_title; }
        [[nodiscard]] Price GetPrice() const { return m_price; }
        [[nodiscard]] const std::shared_ptr<Author>& GetAuthor() const { return m_author; }
        [[nodiscard]] const std::shared_ptr<Genre>& GetGenre() const { return m_genre; }
        [[nodiscard]] bool IsAvailable() const { return m_available; }
        void WithdrawFromSale() { m_available = false; }

        [[nodiscard]] virtual std::string GetFormat() const = 0;
        [[nodiscard]] virtual std::string Describe() const = 0;
        [[nodiscard]] virtual std::unique_ptr<BaseProduct> Clone() const = 0;
    };

}