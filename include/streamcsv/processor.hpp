#pragma once
#include<cstddef>
#include "streamcsv/filter.hpp"
#include<optional>
#include "streamcsv/aggregator.hpp"
#include<filesystem>
#include<string>

namespace streamcsv{
    struct QueryConfig{
        bool has_header_ = false;
        std::size_t target_col_ = 0;
        char delimiter_ = ',';
        std::optional<Filter> filter_;
    };
    struct FileResult{
        std::filesystem::path path;
        std::optional<SummaryStats> stats;
        std::string err;
    };
    [[nodiscard]] SummaryStats process_file(const std::filesystem::path& path, const QueryConfig& config);
    [[nodiscard]] std::vector<FileResult> process_files(const std::vector<std::filesystem::path>& paths, const QueryConfig& config, std::size_t num_threads);
}
