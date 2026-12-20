#pragma once
#include "BaseProduct.hpp"
#include "Transaction.hpp"
#include "RecommendationList.hpp"
#include "Price.hpp"
#include <vector>
#include <map>
#include <memory>
#include <string>
#include <string_view>

namespace bookstore {

    class Reader;

    class Shop {
    private:
        std::vector<std::shared_ptr<BaseProduct>> m_catalog;
        std::map<int, std::shared_ptr<BaseProduct>> m_catalogById;
        std::vector<Transaction> m_transactions;

    public:
        void AddProduct(std::shared_ptr<BaseProduct> product);
        [[nodiscard]] const std::vector<std::shared_ptr<BaseProduct>>& Catalog() const { return m_catalog; }

        [[nodiscard]] std::shared_ptr<BaseProduct> FindById(int id) const;
        [[nodiscard]] std::shared_ptr<BaseProduct> FindByTitle(std::string_view title) const;

        void PrintCatalog() const;
        void PrintAvailable() const;
        void PrintSortedByPrice() const;
        void PrintTransactions() const;

        void SellToReader(Reader& reader, int bookId, int quantity = 1);
        void BuildRecommendations(Reader& reader) const;

        [[nodiscard]] Price AveragePrice() const;
    };

}