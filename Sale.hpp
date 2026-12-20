#pragma once
#include "BaseProduct.hpp"
#include "IDiscountPolicy.hpp"
#include <memory>

namespace bookstore {

    class Sale {
    private:
        std::shared_ptr<BaseProduct> m_product;
        std::unique_ptr<IDiscountPolicy> m_policy;

    public:
        Sale(std::shared_ptr<BaseProduct> product,
            std::unique_ptr<IDiscountPolicy> policy);
        ~Sale() = default;

        void SetPolicy(std::unique_ptr<IDiscountPolicy> policy);
        void PrintFinalPrice() const;
        [[nodiscard]] double FinalPrice() const;
    };

}