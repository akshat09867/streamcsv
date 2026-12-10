#include"streamcsv/aggregator.hpp"
#include<optional>
#include<algorithm>
#include<array>

namespace streamcsv{
    void PSquareMedian::update(double x) noexcept{
        int k=0;
        if(count_<5){
            q_[count_++]=x;
            if(count_==5) std::sort(q_.begin(), q_.end());
            return;
        }
        if(x<q_[0]){
            q_[0]=x;
            k=0;
        }
        else if(x<q_[1]) k=0;
        else if(x<q_[2]) k=1;
        else if(x<q_[3]) k=2;
        else if(x<q_[4]) k=3;
        else{
            q_[4]=x;
            k=3;
        }
        for(size_t i=k+1;i<5;i++){
            n_[i]++;
        }
        for(size_t i=0;i<5;i++){
            n_prime_[i]+= dn_prime_[i];
        }
        for(int i=1; i<=3; i++){
            double qe_=0;
            int d=0;
            if(n_prime_[i]-n_[i]>=1 && n_[i+1]-n_[i]>1) {
                d=1;
                qe_= q_[i]+ (1/(n_[i+1]-n_[i-1]))*((n_[i]-n_[i-1]+1)*(q_[i+1]-q_[i])/(n_[i+1]-n_[i]) + (n_[i+1]-n_[i]-1)*(q_[i]-q_[i-1])/(n_[i]-n_[i-1]));
            }
            else if(n_prime_[i]-n_[i]<=-1 && n_[i-1]-n_[i]< -1) {
                d=-1;
                qe_= q_[i]+ (-1/(n_[i+1]-n_[i-1]))*((n_[i]-n_[i-1]-1)*(q_[i+1]-q_[i])/(n_[i+1]-n_[i]) + (n_[i+1]-n_[i]+1)*(q_[i]-q_[i-1])/(n_[i]-n_[i-1]));
            }
            if(d==0) continue;
            bool f_= q_[i-1] < qe_;

            if (f_ && qe_<q_[i+1]) q_[i]=qe_;
            else {
             q_[i]= q_[i] + d* (q_[i+d]- q_[i])/(n_[i+d]-n_[i]);
            }
            if(d==1) n_[i]+=1;
            else  n_[i]-=1;
        }
        count_++;
    }
    std::optional<double> PSquareMedian::estimate() const noexcept{
        if(count_==0) return std::nullopt;
        if(count_<5){
            auto sorted =q_;
            std::sort(sorted.begin(),sorted.begin()+count_);
            if (count_ % 2 == 1) {
                            return sorted[count_ / 2];
                        }
            return (sorted[count_ / 2 - 1] + sorted[count_ / 2]) / 2.0;
        }
        return q_[2];
    }
    std::size_t PSquareMedian::count() const noexcept{
        return count_;
    }

    void SummaryStats::add(double x) noexcept{
        if(count_==0){
            min_=x;
            max_=x;
        }
        else{
            min_= std::min(*min_, x);
            max_ = std::max(*max_, x);
        }
        sum_+= x;
        count_++;
        median_.update(x);
    }
    void SummaryStats::record_invalid() noexcept{
        invalid_count_++;
    }
    std::size_t SummaryStats::count() const noexcept{
        return count_;
    }
    std::size_t SummaryStats::invalid_count() const noexcept{
        return invalid_count_;
    }
    std::optional<double> SummaryStats::min() const noexcept{
        return min_;
    }
    std::optional<double> SummaryStats::max() const noexcept{
        return max_;
    }
    double SummaryStats::sum() const noexcept{
        return sum_;
    }
    std::optional<double> SummaryStats::median() const noexcept{
        return median_.estimate();
    }
    std::optional<double> SummaryStats::mean() const noexcept{
        if(count_==0) return std::nullopt;
        return sum_/count_;
    }
}
