#pragma once
#include "BaseProduct.hpp"
#include "ISellable.hpp"

namespace bookstore {

    class EBook final : public BaseProduct, public ISellable {
    private:
        double m_fileSizeMb;

    public:
        EBook(std::string_view title,
            std::shared_ptr<Author> author,
            std::shared_ptr<Genre> genre,
            Price price, double size);
        ~EBook() noexcept override = default;

        [[nodiscard]] std::string GetFormat() const override { return "Электронная"; }
        [[nodiscard]] std::string Describe() const override;
        [[nodiscard]] std::unique_ptr<BaseProduct> Clone() const override;

        void Sell(int quantity) override;
        [[nodiscard]] bool IsAvailable() const override { return BaseProduct::IsAvailable(); }
    };

}