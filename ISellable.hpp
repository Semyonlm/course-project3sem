#pragma once
#include <string_view>

namespace bookstore {

    class ISellable {
    public:
        virtual ~ISellable() = default;
        virtual void Sell(int quantity) = 0;
        [[nodiscard]] virtual bool IsAvailable() const = 0;
    };

}