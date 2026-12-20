#include "Reader.hpp"
#include "BaseProduct.hpp"
#include "Exceptions.hpp"
#include <iostream>

namespace bookstore {

    Reader::Reader(std::string_view name)
        : m_name{ name }
        , m_recommendations{ name } {
    }

    void Reader::RateBook(const BaseProduct& book, int rating) {
        if (rating < 1 || rating > 5) {
            throw InvalidRatingException(rating);
        }
        m_ratings[book.GetId()] = rating;
        m_hasActivity = true;
        std::cout << "Читатель " << m_name << " оценил \""
            << book.GetTitle() << "\" на " << rating << " из 5\n";
    }

    bool Reader::BuyBook(const std::shared_ptr<BaseProduct>& book, int quantity) {
        if (!book) return false;
        if (!book->IsAvailable()) {
            std::cout << "Ошибка: книга \"" << book->GetTitle()
                << "\" снята с продажи\n";
            return false;
        }
        if (HasPurchased(book->GetTitle())) {
            std::cout << "Ошибка: книга \"" << book->GetTitle()
                << "\" уже куплена\n";
            return false;
        }

        m_purchasedTitles.push_back(book->GetTitle());
        m_hasActivity = true;
        m_preferredGenres.insert(book->GetGenre()->GetName());

        std::cout << "Читатель " << m_name << " купил \""
            << book->GetTitle() << "\" x" << quantity << "\n";
        return true;
    }

    void Reader::AddToFavorites(const std::shared_ptr<BaseProduct>& book) {
        if (!book) return;
        if (std::find(m_favoriteIds.begin(), m_favoriteIds.end(), book->GetId()) == m_favoriteIds.end()) {
            m_favoriteIds.push_back(book->GetId());
            m_hasActivity = true;
            m_preferredGenres.insert(book->GetGenre()->GetName());
            std::cout << "Читатель " << m_name << " добавил \""
                << book->GetTitle() << "\" в избранное\n";
        }
    }

    void Reader::AddPreferredGenre(std::string_view genre) {
        m_preferredGenres.insert(std::string(genre));
        m_hasActivity = true;
        std::cout << "Читатель " << m_name << " предпочитает жанр \"" << genre << "\"\n";
    }

    bool Reader::HasPurchased(std::string_view title) const {
        return std::find(m_purchasedTitles.begin(), m_purchasedTitles.end(), title)
            != m_purchasedTitles.end();
    }

    bool Reader::HasRated(int bookId) const {
        return m_ratings.find(bookId) != m_ratings.end();
    }

    void Reader::PrintStatus() const {
        std::cout << "\n=== Читатель: " << m_name << " ===\n";
        std::cout << "Купленные книги: ";
        if (m_purchasedTitles.empty()) {
            std::cout << "(нет)\n";
        }
        else {
            for (const auto& t : m_purchasedTitles) std::cout << "\"" << t << "\" ";
            std::cout << "\n";
        }
        std::cout << "Избранное: " << m_favoriteIds.size() << " книг\n";
        std::cout << "Оценок: " << m_ratings.size() << "\n";
        std::cout << "Предпочитаемые жанры: ";
        for (const auto& g : m_preferredGenres) std::cout << g << " ";
        std::cout << "\nРекомендации:\n";
        m_recommendations.Print();
    }

}