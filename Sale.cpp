#include "Sale.hpp"
#include <iostream>

namespace bookstore {

    Sale::Sale(std::shared_ptr<BaseProduct> product,
        std::unique_ptr<IDiscountPolicy> policy)
        : m_product{ std::move(product) }
        , m_policy{ std::move(policy) } {
    }

    void Sale::SetPolicy(std::unique_ptr<IDiscountPolicy> policy) {
        m_policy = std::move(policy);
    }

    double Sale::FinalPrice() const {
        return m_policy->Apply(static_cast<double>(m_product->GetPrice().TotalKopecks()) / 100.0);
    }

    void Sale::PrintFinalPrice() const {
        std::cout << "Товар: " << m_product->GetTitle()
            << " | Итоговая цена: " << FinalPrice() << " руб.\n";
    }

}