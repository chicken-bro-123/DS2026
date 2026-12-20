#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <cstdlib>
#include <cmath>
#include "../../mystl/vector.h"

struct Record {
    long long id;
    int station;
    int err;

    static bool absErrLess(const Record& a, const Record& b) {
        return std::abs(a.err) < std::abs(b.err);
    }
};

namespace sort_lib {

template<typename T, typename CMP>
void insertion_sort(mystl::vector<T>& arr, CMP cmp) {
    size_t n = arr.size();
    for(size_t i=1; i<n; ++i) {
        T tmp = arr[i];
        size_t j = i;
        for(; j>0 && cmp(tmp, arr[j-1]); j--) {
            arr[j] = arr[j-1];
        }
        arr[j] = tmp;
    }
}

template<typename T, typename CMP>
void shell_sort(mystl::vector<T>& arr, CMP cmp) {
    size_t n = arr.size();
    if(n <= 1) return;
    size_t gap = 1;
    while(gap*2 +1 < n) {
        gap = gap*2 + 1;
    }
    for(; gap >=1; gap = (gap-1)/2 ) {
        for(size_t i=gap; i<n; i++) {
            T tmp = arr[i];
            size_t j = i;
            for(; j>=gap && cmp(tmp, arr[j-gap]); j -= gap) {
                arr[j] = arr[j-gap];
            }
            arr[j] = tmp;
        }
    }
}

template<typename T, typename CMP>
size_t partition(mystl::vector<T>& arr, size_t low, size_t high, CMP cmp) {
    T pivot = arr[high];
    size_t i = low;
    for(size_t j=low; j<high; j++) {
        if(cmp(arr[j], pivot)) {
            std::swap(arr[i], arr[j]);
            i++;
        }
    }
    std::swap(arr[i], arr[high]);
    return i;
}

template<typename T, typename CMP>
void quick_sort_rec(mystl::vector<T>& arr, size_t low, size_t high, CMP cmp) {
    if(low >= high) return;
    size_t pi = partition(arr, low, high, cmp);
    if(pi>0) quick_sort_rec(arr, low, pi-1, cmp);
    quick_sort_rec(arr, pi+1, high, cmp);
}

template<typename T, typename CMP>
void quick_sort(mystl::vector<T>& arr, CMP cmp) {
    if(arr.size() <=1) return;
    quick_sort_rec(arr, 0, arr.size()-1, cmp);
}

template<typename T>
void merge(mystl::vector<T>& arr, mystl::vector<T>& buf, size_t l, size_t mid, size_t r) {
    size_t i=l, j=mid+1, k=l;
    while(i<=mid && j<=r) {
        if(Record::absErrLess(arr[i], arr[j])) {
            buf[k++] = arr[i++];
        } else {
            buf[k++] = arr[j++];
        }
    }
    while(i<=mid) buf[k++] = arr[i++];
    while(j<=r) buf[k++] = arr[j++];
    for(size_t p=l; p<=r; p++) arr[p]=buf[p];
}

template<typename T>
void merge_sort_rec(mystl::vector<T>& arr, mystl::vector<T>& buf, size_t l, size_t r) {
    if(l >= r) return;
    size_t mid = l + (r-l)/2;
    merge_sort_rec(arr, buf, l, mid);
    merge_sort_rec(arr, buf, mid+1, r);
    merge(arr, buf, l, mid, r);
}

template<typename T, typename CMP>
void merge_sort(mystl::vector<T>& arr, CMP /*cmp*/) {
    size_t n = arr.size();
    if(n <=1) return;
    mystl::vector<T> buf(n);
    merge_sort_rec(arr, buf, 0, n-1);
}

template<typename T, typename CMP>
void perc_down(mystl::vector<T>& arr, size_t i, size_t n, CMP cmp) {
    T tmp = arr[i];
    size_t child;
    for( ; (child = i*2+1) < n; i = child ) {
        if(child+1 < n && cmp(arr[child], arr[child+1])) {
            child++;
        }
        if(cmp(tmp, arr[child])) {
            arr[i] = arr[child];
        } else break;
    }
    arr[i] = tmp;
}

template<typename T, typename CMP>
void heap_sort(mystl::vector<T>& arr, CMP cmp) {
    size_t n = arr.size();
    if(n <=1) return;
    for(int i = (int)n/2 -1; i >=0; i--) {
        perc_down(arr, (size_t)i, n, cmp);
    }
    for(size_t j = n-1; j>0; j--) {
        std::swap(arr[0], arr[j]);
        perc_down(arr, 0, j, cmp);
    }
}

}//namespace sort_lib

size_t nearest_rank_idx(size_t n, double p) {
    double val = p * (double)n;
    size_t k = (size_t)std::ceil(val);
    if(k<1) k=1;
    if(k>n) k=n;
    return k-1; //转0下标
}

bool load_records(const std::string& path, mystl::vector<Record>& out) {
    std::ifstream fin(path, std::ios::in);
    if(!fin.is_open()) {
        std::cerr<<"无法打开文件："<<path<<std::endl;
        return false;
    }
    out.clear();
    size_t n;
    fin >> n;
    for(size_t i=0; i<n; i++) {
        Record r;
        fin >> r.id >> r.station >> r.err;
        out.push_back(r);
    }
    fin.close();
    return true;
}

void write_sorted(const std::string& path, const mystl::vector<Record>& vec) {
    std::ofstream fout(path, std::ios::out);
    fout << vec.size() << "\n";
    for(size_t i=0;i<vec.size();i++) {
        const auto& r = vec[i];
        fout << r.id << " " << r.station << " " << r.err << "\n";
    }
    fout.close();
}

void print_stats(const mystl::vector<Record>& sorted) {
    size_t n = sorted.size();
    if(n==0) return;
    size_t p50_idx = nearest_rank_idx(n,0.50);
    size_t p95_idx = nearest_rank_idx(n,0.95);
    size_t p99_idx = nearest_rank_idx(n,0.99);

    int p50_val = std::abs(sorted[p50_idx].err);
    int p95_val = std::abs(sorted[p95_idx].err);
    int p99_val = std::abs(sorted[p99_idx].err);

    int max_abs = 0;
    size_t over_count = 0;
    for(size_t i=0;i<n;i++) {
        int a = std::abs(sorted[i].err);
        if(a>max_abs) max_abs = a;
        if(a>100) over_count++;
    }
    std::cout<<"P50="<<p50_val<<" P95="<<p95_val<<" P99="<<p99_val
             <<" MAX="<<max_abs<<" OUT="<<over_count<<"\n";
}

template<typename FUNC, typename T>
double time_sort(const mystl::vector<T>& src, FUNC sort_func) {
    mystl::vector<T> copy = src;
    auto t0 = std::chrono::high_resolution_clock::now();
    sort_func(copy);
    auto t1 = std::chrono::high_resolution_clock::now();
    auto dur = std::chrono::duration_cast<std::chrono::microseconds>(t1-t0);
    return (double)dur.count() / 1000.0;
}

int main() {
    std::cout<<"==== DS2026 exp4 百万计量记录排序 ====\n";
    std::string datafile = "data/readings_demo.txt";
    mystl::vector<Record> raw;
    if(!load_records(datafile, raw)) {
        std::cerr<<"读取数据失败，请确认data/readings_demo.txt存在\n";
        return 1;
    }
    std::cout<<"载入记录条数："<<raw.size()<<"\n";

    mystl::vector<Record> vec_shell = raw;
    sort_lib::shell_sort(vec_shell, Record::absErrLess);
    write_sorted("sorted.txt", vec_shell);
    std::cout<<"[希尔排序完成，输出sorted.txt] ";
    print_stats(vec_shell);

    std::cout<<"\n---8条小样例希尔排序演示---\n";
    mystl::vector<int> demo8;
    int d8[]={8,1,7,2,6,3,5,4};
    for(auto x:d8) demo8.push_back(x);
    sort_lib::shell_sort(demo8, std::less<int>{});
    for(size_t i=0;i<demo8.size();i++) std::cout<<demo8[i]<<" ";
    std::cout<<"\n";

    return 0;
}
