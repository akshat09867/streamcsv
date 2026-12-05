#include "streamcsv/mapped_file.hpp"
#include "streamcsv/aggregator.hpp"

#include <algorithm>
#include <iostream>
#include<iomanip>
#include<random>
#include<vector>
#include<cmath>

using namespace std;

int main(){
    constexpr std::size_t N = 100000;
        constexpr int NUM_TESTS = 20;

        double total_absolute_error = 0.0;
        double total_relative_error = 0.0;
        double maximum_absolute_error = 0.0;

        std::cout << std::fixed << std::setprecision(8);

        std::cout << "================ P² Median Benchmark ================\n";
        std::cout << "Observations per test : " << N << '\n';
        std::cout << "Number of tests       : " << NUM_TESTS << '\n';
        std::cout << "Distribution          : Uniform [10000, 30000]\n\n";

        std::cout << std::setw(6) << "Test"
                  << std::setw(18) << "Exact Median"
                  << std::setw(20) << "Estimated Median"
                  << std::setw(18) << "Abs. Error"
                  << std::setw(18) << "Rel. Error (%)"
                  << '\n';

        std::cout << std::string(80, '-') << '\n';

        for (int test = 1; test <= NUM_TESTS; ++test) {
            std::mt19937 gen(42 + test);
            std::uniform_real_distribution<double> dist(10000.0, 30000.0);

            streamcsv::PSquareMedian agg;
            std::vector<double> values;
            values.reserve(N);

            for (std::size_t i = 0; i < N; ++i) {
                double x = dist(gen);
                agg.update(x);
                values.push_back(x);
            }

            const std::size_t mid = N / 2;

            std::nth_element(
                values.begin(),
                values.begin() + mid,
                values.end()
            );

            double upper_middle = values[mid];

            std::nth_element(
                values.begin(),
                values.begin() + mid - 1,
                values.begin() + mid
            );

            double lower_middle = values[mid - 1];

            double exact_median = (lower_middle + upper_middle) / 2.0;

            auto estimated_median = agg.estimate();

            if (!estimated_median) {
                std::cerr << "Failed to calculate median in test "
                          << test << '\n';
                return 1;
            }

            double absolute_error =
                std::abs(*estimated_median - exact_median);

            double relative_error =
                (absolute_error / std::abs(exact_median)) * 100.0;

            total_absolute_error += absolute_error;
            total_relative_error += relative_error;

            maximum_absolute_error =
                std::max(maximum_absolute_error, absolute_error);

            std::cout << std::setw(6) << test
                      << std::setw(18) << exact_median
                      << std::setw(20) << *estimated_median
                      << std::setw(18) << absolute_error
                      << std::setw(18) << relative_error
                      << '\n';
        }

        double mean_absolute_error =
            total_absolute_error / NUM_TESTS;

        double mean_relative_error =
            total_relative_error / NUM_TESTS;

        std::cout << "\n================ Benchmark Summary ================\n";

        std::cout << "Mean absolute error : "
                  << mean_absolute_error << '\n';

        std::cout << "Maximum absolute error : "
                  << maximum_absolute_error << '\n';

        std::cout << "Mean relative error : "
                  << mean_relative_error << "%\n";

        std::cout << "====================================================\n";

        return 0;
}
