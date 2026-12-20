#pragma once
#include <memory>
#include <vector>
#include <string>
#include <string_view>

namespace bookstore {

    class BaseProduct;

    class RecommendationList {
    private:
        inline static constexpr std::size_t MAX_SIZE = 5;
        std::string m_ownerName;
        std::vector<std::weak_ptr<BaseProduct>> m_books;

    public:
        explicit RecommendationList(std::string_view ownerName);
        ~RecommendationList() = default;

        bool AddBook(const std::shared_ptr<BaseProduct>& book);
        void Clear();
        [[nodiscard]] std::size_t GetSize() const;
        [[nodiscard]] bool Contains(const std::shared_ptr<BaseProduct>& book) const;
        void Print() const;
    };

}