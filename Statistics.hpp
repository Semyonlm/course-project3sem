#pragma once
#include <concepts>
#include <vector>
#include <numeric>
#include <algorithm>

namespace bookstore {

    template <typename T>
    concept Numeric = std::integral<T> || std::floating_point<T>;

    template <Numeric T>
    class Statistics {
    private:
        std::vector<T> m_values;
    public:
        void Add(T v) { m_values.push_back(v); }
        [[nodiscard]] std::size_t Count() const { return m_values.size(); }
        [[nodiscard]] T Average() const {
            if (m_values.empty()) return T{};
            return std::accumulate(m_values.begin(), m_values.end(), T{}) /
                static_cast<T>(m_values.size());
        }
        [[nodiscard]] T Min() const {
            return m_values.empty() ? T{} : *std::min_element(m_values.begin(), m_values.end());
        }
        [[nodiscard]] T Max() const {
            return m_values.empty() ? T{} : *std::max_element(m_values.begin(), m_values.end());
        }
    };

}