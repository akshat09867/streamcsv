#pragma once
#include<optional>
#include<cstddef>
#include<array>

namespace streamcsv{
    class PSquareMedian{
        std::size_t count_=0;
        std::array<double, 5> q_{};
        std::array<double, 5> n_={1,2,3,4,5};
        std::array<double, 5> n_prime_={1,2,3,4,5};
        std::array<double, 5> dn_prime_={0, 0.25, 0.5, 0.75, 1};
        public:
            void update(double x) noexcept;
            [[nodiscard]] std::optional<double> estimate() const noexcept;
            [[nodiscard]] std::size_t count() const noexcept;
    };
}
