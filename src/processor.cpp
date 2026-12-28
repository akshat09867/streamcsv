#include "streamcsv/processor.hpp"
#include "streamcsv/filter.hpp"
#include "streamcsv/csv_parser.hpp"
#include "streamcsv/aggregator.hpp"
#include "streamcsv/mapped_file.hpp"
#include "streamcsv/thread_pool.hpp"
#include<filesystem>
#include<optional>
#include<string_view>
#include<algorithm>
#include<exception>

namespace streamcsv{
    SummaryStats process_file(const std::filesystem::path& path, const QueryConfig& config){
        Mappedfile file(path);
        std::string_view rem_ = file.view();
        SummaryStats stats;
        std::vector<std::string_view> fields_row_;
        std::string_view line_;
        if(config.has_header_==true && !next_line(rem_, line_)) return stats;
        while(next_line(rem_, line_)){
            if(line_.empty()) continue;
            split_fields(fields_row_, line_, config.delimiter_);
            if(config.filter_!=std::nullopt && !config.filter_->matches(fields_row_)) continue;
                 if(config.target_col_ >= fields_row_.size()) {
                     stats.record_invalid();
                     continue;
                 }
                 std::optional<double> actual_ = parse_double(fields_row_[config.target_col_]);
                 if(actual_==std::nullopt){
                     stats.record_invalid();
                     continue;
                 }
                 stats.add(*actual_);
        }
        return stats;
    }
    std::vector<FileResult> process_files(const std::vector<std::filesystem::path>& paths, const QueryConfig& config, std::size_t num_threads){
        if(paths.empty()) return {};
        std::vector<FileResult> results(paths.size());
        {
            ThreadPool pool(std::min<std::size_t>(num_threads, paths.size()));
            for(std::size_t i=0; i<paths.size(); i++){
                pool.enqueue([&, i](){
                    try{
                        results[i].path = paths[i];
                        results[i].stats = process_file(results[i].path, config);
                    }
                    catch(const std::exception &err){
                        results[i].err=err.what();
                    }
                    catch(...){
                        results[i].err = "Unknown error";
                    }
                });


            }
        }
        return results;
    }
}
