#pragma once
#include <vector>
#include <map>
#include <array>
#include <memory>
#include <variant>
#include <string>
#include <iostream>
#include <algorithm>
#include <functional>
#include "BaseProduct.hpp"
#include "ISellable.hpp" 
#include "Price.hpp"

namespace bookstore {

    struct Cash { Price amount; };
    struct Card { Price amount; std::string lastDigits; };
    struct BonusPoints { int points; };

    class Shop {
    private:
        std::vector<std::shared_ptr<BaseProduct>> m_catalog;
        std::map<int, std::shared_ptr<BaseProduct>> m_catalogById;

    public:
        void AddProduct(std::shared_ptr<BaseProduct> product) {
            m_catalog.push_back(product);
            m_catalogById[product->GetId()] = product;
        }

        [[nodiscard]] const std::vector<std::shared_ptr<BaseProduct>>& GetCatalog() const {
            return m_catalog;
        }

        void PrintSortedByPrice() {
            std::sort(m_catalog.begin(), m_catalog.end(), [](const auto& left, const auto& right) {
                return left->GetPrice() < right->GetPrice();
                });

            std::cout << "Каталог, отсортированный по цене\n";
            for (const auto& item : m_catalog) {
                std::cout << item->GetTitle() << " : " << item->GetPrice() << "\n";
            }
        }

        void PrintAvailableProducts() {
            std::cout << "Доступные к продаже товары\n";
            for (const auto& item : m_catalog) {
                if (auto sellable = dynamic_cast<ISellable*>(item.get())) {
                    if (sellable->IsAvailable()) {
                        std::cout << item->GetTitle() << "\n";
                    }
                }
            }
        }

        void ProcessPayment(const std::variant<Cash, Card, BonusPoints>& payment) {
            std::visit([](const auto& p) {
                using T = std::decay_t<decltype(p)>;
                if constexpr (std::is_same_v<T, Cash>) {
                    std::cout << "Оплачено наличными: " << p.amount << "\n";
                }
                else if constexpr (std::is_same_v<T, Card>) {
                    std::cout << "Оплачено картой *" << p.lastDigits << ": " << p.amount << "\n";
                }
                else if constexpr (std::is_same_v<T, BonusPoints>) {
                    std::cout << "Списано бонусов: " << p.points << "\n";
                }
                }, payment);
        }
    };
}