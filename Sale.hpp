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
        Sale(std::shared_ptr<BaseProduct> product, std::unique_ptr<IDiscountPolicy> policy)
            : m_product{ std::move(product) }, m_policy{ std::move(policy) } {
        }

        void SetPolicy(std::unique_ptr<IDiscountPolicy> policy) {
            m_policy = std::move(policy);
        }

        void PrintFinalPrice() const {
            double finalPrice = m_policy->CalculateDiscount(m_product->GetPrice());
            std::cout << "Товар: " << m_product->GetTitle()
                << " | Итоговая цена: " << finalPrice << " руб.\n";
        }
    };

} // namespace bookstore