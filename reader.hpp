#pragma once
#include "RecommendationList.hpp"
#include <string>
#include <string_view>
#include <memory>
#include <vector>
#include <set>
#include <map>

namespace bookstore {

    class BaseProduct;

    class Reader {
    private:
        std::string m_name;
        RecommendationList m_recommendations;
        std::vector<std::string> m_purchasedTitles;
        std::vector<int> m_favoriteIds;
        std::map<int, int> m_ratings;
        std::set<std::string> m_preferredGenres;
        bool m_hasActivity{ false };

    public:
        explicit Reader(std::string_view name);

        void RateBook(const BaseProduct& book, int rating);
        bool BuyBook(const std::shared_ptr<BaseProduct>& book, int quantity = 1);
        void AddToFavorites(const std::shared_ptr<BaseProduct>& book);
        void AddPreferredGenre(std::string_view genre);

        [[nodiscard]] bool HasPurchased(std::string_view title) const;
        [[nodiscard]] bool HasRated(int bookId) const;
        [[nodiscard]] const std::string& GetName() const { return m_name; }
        [[nodiscard]] const std::vector<std::string>& GetPurchasedTitles() const { return m_purchasedTitles; }
        [[nodiscard]] const std::vector<int>& GetFavoriteIds() const { return m_favoriteIds; }
        [[nodiscard]] const std::map<int, int>& GetRatings() const { return m_ratings; }
        [[nodiscard]] const std::set<std::string>& GetPreferredGenres() const { return m_preferredGenres; }
        [[nodiscard]] bool HasActivity() const { return m_hasActivity; }
        [[nodiscard]] RecommendationList& Recommendations() { return m_recommendations; }
        [[nodiscard]] const RecommendationList& Recommendations() const { return m_recommendations; }

        void PrintStatus() const;
    };

}