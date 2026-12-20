#pragma once
#include <string>
#include <string_view>
#include <memory>

namespace bookstore {

    class BaseProduct;
    class Shop;

    class Administrator {
    private:
        std::string m_name;
        Shop* m_shop{ nullptr };

    public:
        Administrator(std::string_view name, Shop* shop);

        void AddBook(std::shared_ptr<BaseProduct> book);
        void ChangeStock(const std::shared_ptr<BaseProduct>& book, int newStock);
        void WithdrawFromSale(const std::shared_ptr<BaseProduct>& book);

        [[nodiscard]] const std::string& GetName() const { return m_name; }
    };

}