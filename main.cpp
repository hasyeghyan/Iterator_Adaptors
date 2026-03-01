#include "adaptors.hpp"
#include <vector>
#include <string>
#include <list>

template <typename In, typename Out>
Out my_copy(In first, In last, Out d) {
    while(first != last) {
        *d = *first;
        ++first;
        ++d;
    }
    return d;
} 



int main() {

    std::vector<std::string> s1 = {"alpha", "betta", "gamma"};
    std::vector<std::string> s2;

    my_copy(my_make_move_iterator(s1.begin()),my_make_move_iterator(s1.begin() + 2), 
    back_insert_iterator<std::vector<std::string>>(s2));
 
    for(const auto& x : s2) std::cout << x << " ";
    std::cout << std::endl;

    std::list<std::string> list_dest = {"Middle"};
    my_copy(my_make_move_iterator(s1.begin() + 2),my_make_move_iterator(s1.end()), 
    front_insert_iterator<std::list<std::string>>(list_dest));

    for(const auto& x : list_dest) std::cout << x << " ";
    std::cout << std::endl;


    std::vector<std::string> sv = {"Start", "End"};
    insert_iterator<std::vector<std::string>> ii(sv, sv.begin() + 1);
    *ii = "insert1";
    *ii = "insert2";

    for(const auto& x : sv) std::cout << x << " ";
    std::cout << std::endl;

    for(const auto& x : s1) {
        std::cout << (x.empty() ? "Empty" : "Non empty");  
    }
    std::cout << std::endl;

    return 0;
}