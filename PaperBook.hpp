#pragma once
#include "BaseProduct.hpp"
#include "ISellable.hpp"

namespace bookstore {

    class PaperBook : public BaseProduct, public ISellable {
    private:
        int m_stock;

    public:
        PaperBook(std::string_view title, std::shared_ptr<Author> author, std::shared_ptr<Genre> genre, Price price, int stock);
        PaperBook(const PaperBook& other);
        ~PaperBook() noexcept override = default;

        PaperBook& operator=(const PaperBook&) = delete;
        PaperBook(PaperBook&&) noexcept = default;
        PaperBook& operator=(PaperBook&&) noexcept = default;

        [[nodiscard]] std::string GetFormat() const override { return "Печатная"; }
        [[nodiscard]] std::string Describe() const override;
        [[nodiscard]] std::unique_ptr<BaseProduct> Clone() const override;

        void Sell(int quantity) override;
        [[nodiscard]] bool IsAvailable() const override {
            return BaseProduct::IsAvailable() && m_stock > 0;
        }
        [[nodiscard]] int GetStock() const { return m_stock; }
        void ChangeStock(int newStock) { m_stock = std::max(0, newStock); }
    };

}