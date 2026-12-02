#pragma once
#include "BaseProduct.hpp"
#include "ISellable.hpp"
#include "Exceptions.hpp"
namespace bookstore {

    class PaperBook : public BaseProduct, public ISellable {
    private:
        int m_stock;

    public:
        PaperBook(std::string_view title, std::shared_ptr<Author> author, double price, int stock);

        PaperBook(const PaperBook& other);

        PaperBook& operator=(const PaperBook&) = delete; 
        PaperBook(PaperBook&&) noexcept = default;
        PaperBook& operator=(PaperBook&&) noexcept = default;
        ~PaperBook() noexcept override;

        [[nodiscard]] std::string GetKind() const { return "Печатная книга"; }
        [[nodiscard]] std::string GetFormat() const override { return "Печатная"; }
        [[nodiscard]] std::string Describe() const override;
        [[nodiscard]] std::unique_ptr<BaseProduct> Clone() const override;
        void Sell(int quantity) override;
        [[nodiscard]] bool IsAvailable() const override { return m_stock > 0; }
    };

} // namespace bookstore