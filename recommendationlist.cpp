#include "RecommendationList.hpp"
#include "BaseProduct.hpp"
#include <iostream>
#include <algorithm>

namespace bookstore {

    RecommendationList::RecommendationList(std::string_view ownerName)
        : m_ownerName{ ownerName } {
    }

    bool RecommendationList::AddBook(const std::shared_ptr<BaseProduct>& book) {
        if (!book) return false;
        if (m_books.size() >= MAX_SIZE) return false;
        if (!book->IsAvailable()) return false;
        if (Contains(book)) return false;

        m_books.push_back(book);
        return true;
    }

    void RecommendationList::Clear() { m_books.clear(); }

    std::size_t RecommendationList::GetSize() const { return m_books.size(); }

    bool RecommendationList::Contains(const std::shared_ptr<BaseProduct>& book) const {
        return std::any_of(m_books.begin(), m_books.end(),
            [&](const auto& w) {
                auto p = w.lock();
                return p && p.get() == book.get();
            });
    }

    void RecommendationList::Print() const {
        if (m_books.empty()) {
            std::cout << "  (рекомендаций нет)\n";
            return;
        }
        for (const auto& w : m_books) {
            if (auto b = w.lock()) {
                std::cout << "  - " << b->GetTitle()
                    << " [" << b->GetGenre()->GetName() << "]\n";
            }
        }
    }

}