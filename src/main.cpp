#include "streamcsv/filter.hpp"
#include "streamcsv/processor.hpp"
#include "streamcsv/csv_parser.hpp"

#include <iostream>
#include<charconv>
#include<cstddef>
#include<string_view>
#include<optional>
#include<string>
#include<exception>
#include<thread>
#include<algorithm>
#include<filesystem>
#include<vector>

namespace{
   std::optional<std::size_t> parse_index(std::string_view sv){
       std::size_t value{};
       auto [ptr, ec] = std::from_chars(sv.data(), sv.data()+sv.size(), value);
       if(ec==std::errc() && ptr==sv.data()+sv.size()) return value;
       return std::nullopt;
   }
   std::optional<streamcsv::FilterOp> parse_op(std::string_view sv){
       if(sv=="eq") return streamcsv::FilterOp::Eq;
       else if(sv=="gt") return streamcsv::FilterOp::Gt;
       else if(sv=="ge") return streamcsv::FilterOp::Ge;
       else if(sv=="lt") return streamcsv::FilterOp::Lt;
       else if(sv=="le") return streamcsv::FilterOp::Le;
       else if(sv=="ne") return streamcsv::FilterOp::Ne;
       return std::nullopt;
   }
   void print_opt(std::string_view label, std::optional<double> val){
       std::cout << label << ": ";
           if (val.has_value()) {
               std::cout << *val << '\n';
           } else {
               std::cout << "N/A\n";
           }
   }

}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: streamcsv <file_path>\n";
        return 1;
    }
    std::vector<std::filesystem::path> file_paths;
    std::size_t num_threads = std::max(1u, std::thread::hardware_concurrency());
    bool had_error = false;
    streamcsv::QueryConfig config;
   for(int i=1; i<argc; i++){
       std::string_view arg= argv[i];
       if(arg== "-h" || arg== "--help"){
           std::cout << "Usage: streamcsv <file_path> [--threads <n>] [--header] [--col <idx>] "
                                    "[--delimiter <char>] [--filter <col> <op> <val>]\n";
           return 0;
       }
       else if(arg== "--threads"){
           if(i+1>=argc){
             std::cerr<<"--thread requires a number\n";
             return 1;
           }
           auto t = parse_index(argv[++i]);
           if(!t) {
               std::cerr<<"--thread requires a number\n";
               return 1;
           }
           num_threads = *t;
       }
       else if(arg == "--header") config.has_header_=true;
       else if(arg=="--col"){
           if(i+1>=argc) {
               std::cerr << "Error: --col requires an index\n";
               return 1;
           }
           auto col = parse_index(argv[++i]);
           if (!col) {
                std::cerr << "Error: invalid column index\n";
                return 1;
            }
           config.target_col_ = *col;
       }
       else if (arg == "--delimiter" || arg == "-d") {
                   if (i + 1 >= argc) {
                       std::cerr << "Error: --delimiter requires a character\n";
                       return 1;
                   }
                   std::string_view delim = argv[++i];
                   if (delim == "\\t") {
                       config.delimiter_ = '\t';
                   } else if (delim.size() == 1) {
                       config.delimiter_ = delim[0];
                   } else {
                       std::cerr << "Error: delimiter must be a single character\n";
                       return 1;
                   }
               }
       else if(arg=="--filter"){
           if (i + 3 >= argc) {
                std::cerr << "Error: --filter requires <col> <op> <val>\n";
                    return 1;
            }
           auto col = parse_index(argv[++i]);
           auto op=parse_op(argv[++i]);
           std::string_view raw_val= argv[++i];
           if (!col || !op) {
                std::cerr << "Error: invalid filter column or operator\n";
                return 1;
            }
           streamcsv::Filter filter;
           filter.col_in_ = *col;
           filter.op_=*op;
           if (auto num_val = streamcsv::parse_double(raw_val)) {
                           filter.target_ = *num_val;
            } else {
                filter.target_ = std::string(raw_val);
                }
           config.filter_ = filter;
       }
       else if (arg.starts_with('-')) {
               std::cerr << "Unknown flag: " << arg << '\n';
               return 1;
           } else {
               file_paths.emplace_back(arg);
           }
   }
   try{
       if(file_paths.empty()){
          std::cerr<<"File path not found\n";
         return 1;
       }
          auto results = streamcsv::process_files(file_paths, config, num_threads);
          std::size_t succeeded_files = 0;
          std::size_t total_count = 0;
          std::size_t total_invalid = 0;
          double total_sum = 0.0;
          std::optional<double> global_min;
          std::optional<double> global_max;
          for(const auto &res: results){
              if(!res.err.empty()){
                  std::cerr<< res.path <<": "<< res.err<<"\n";
                  had_error=true;
              }
              if(res.stats.has_value()){
                  std::cout<<res.path<<'\n';
                  print_opt("Mean", res.stats->mean());
                  std::cout<<"Invalid "<< res.stats->invalid_count()<<'\n';
                  std::cout<<"Count "<< res.stats->count()<<'\n';
                  print_opt("Sum", res.stats->sum());
                  print_opt("Min", res.stats->min());
                  print_opt("Max", res.stats->max());
                  print_opt("P2 Median", res.stats->median());
                  succeeded_files++;
                  total_count += res.stats->count();
                  total_invalid += res.stats->invalid_count();
                  total_sum += res.stats->sum();
                  if(auto m = res.stats->min()){
                     if(!global_min) global_min = *m;
                     else global_min = std::min(*global_min,*m);
                  }
                  if(auto m = res.stats->max()){
                     if(!global_max) global_max = *m;
                     else global_max = std::max(*global_max, *m);
                  }
              }
          }
          if(succeeded_files>1){
              std::cout<<"GlobalSum: "<< total_sum<<'\n';
              print_opt("GlobalMin", global_min);
              print_opt("GlobalMax", global_max);
              std::cout<<"GlobalInvalid: "<< total_invalid<<'\n';
              std::optional global_mean = total_sum/static_cast<double> (total_count);
              if(global_mean!=std::nullopt){
               global_mean=(total_count>0) ? std::optional<double>(total_sum / static_cast<double>(total_count)): std::nullopt;
               print_opt("GlobalMean", global_mean);
              }
          }

      }
   catch(const std::exception& err){
       std::cerr<<err.what()<<'\n';
       return 1;
   }

    return had_error? 1:0;
}
