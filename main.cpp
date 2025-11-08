#include <iostream>
#include <algorithm>
#include <vector>
#include <functional>

template <typename Iterator,typename Func>
void my_for_each(Iterator begin,Iterator end,Func func) {
    for (;begin != end;++begin) {
        func(*begin);
    }
};
template <typename Iterator,typename Func>
Iterator my_transform(Iterator begin,Iterator end,Iterator fillBegin,Func func) {
    for (;begin != end;++begin) {
        *fillBegin = func(*begin);
        ++fillBegin;
    }
    return fillBegin;
}
template <typename Iterator,typename Func>
Iterator my_copy_if(Iterator begin,Iterator end,Iterator fillBegin,Func func) {
    for (;begin != end;++begin) {
        if (func(*begin)) {
            *fillBegin = *begin;
            ++fillBegin;
        }
    }
    return fillBegin;
}
template <typename Iterator,typename Func>
Iterator my_find_if(Iterator begin,Iterator end,Func func) {
    for (;begin != end;++begin) {
        if (func(*begin)) {
            return begin;
        }
    }
    return end;
}
template <typename Iterator,typename T,typename Func>
T my_accumulate(Iterator begin,Iterator end,T init,Func func) {
    T result = init;
    for (;begin != end;++begin) {
        result = func(result,*begin);
    }
    return result;
}
template <typename Iterator, typename Func>
Iterator my_remove_if(Iterator begin, Iterator end, Func func) {
    Iterator new_end = begin;
    for (Iterator it = begin; it != end; ++it) {
        if (!func(*it)) {
            *new_end = *it;
            ++new_end;
        }
    }
    return new_end;
}



int main(){
    std::vector<int> vec = {1,2,3,45,5,6,8,12};
    std::vector<int> out(vec.size());
    // my_for_each(vec.begin(), vec.end(), [](int& x) { x *= 2; });
    // for (const int i : vec) {
    //     std::cout << i << std::endl;
    // }
    // my_transform(vec.begin(), vec.end(), out.begin(), [](int x) { return x + 1; });
    // for (auto x : out) {
    //     std::cout << x << std::endl;
    // }
    // my_copy_if(vec.begin(), vec.end(), out.begin(), [](int x) { return x % 2 == 0; });
    // int sum = my_accumulate(vec.begin(), vec.end(), 0, std::plus<int>());
    // std::cout << sum << std::endl;
    auto new_end = my_remove_if(vec.begin(), vec.end(), [](int x) { return x % 2 == 0; });
    vec.erase(new_end, vec.end());
    for (const auto i : vec) {
        std::cout << i << std::endl;
    }

}