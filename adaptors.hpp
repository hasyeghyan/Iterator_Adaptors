#ifndef ADAPTER_HPP
#define ADAPTER_HPP

#include <iostream>

//back_insert_iterator
template <typename Container>
class back_insert_iterator {
    private:
        Container* cont;
    public:
       constexpr explicit back_insert_iterator(Container& c) : cont{&c} {}
      
       constexpr back_insert_iterator& operator=(const typename Container::value_type& value);
       constexpr back_insert_iterator& operator=(typename Container::value_type&& value );
      
       constexpr back_insert_iterator& operator*() { return *this; }
       constexpr back_insert_iterator& operator++() { return *this; }
       constexpr back_insert_iterator operator++(int) { return *this; }
};

template <typename Container>
constexpr back_insert_iterator<Container>& back_insert_iterator<Container>::operator=(const typename Container::value_type& value) {
    (*cont).push_back(value);
    return *this;
}

template <typename Container>
constexpr back_insert_iterator<Container>& back_insert_iterator<Container>::operator=(typename Container::value_type&& value) {
    (*cont).push_back(std::move(value));
    return *this;
}

//front_insert_iterator
template <typename Container>
class front_insert_iterator {
    private:
        Container* cont;
    public:
       constexpr explicit front_insert_iterator(Container& c) : cont{&c} {}
       
       constexpr front_insert_iterator& operator=(const typename Container::value_type& value);
       constexpr front_insert_iterator& operator=(typename Container::value_type&& value );
       
       constexpr front_insert_iterator& operator*() { return *this; }
       constexpr front_insert_iterator& operator++() { return *this; }
       constexpr front_insert_iterator operator++(int) { return *this; }
};

template <typename Container>
constexpr front_insert_iterator<Container>& front_insert_iterator<Container>::operator=(const typename Container::value_type& value) {
    (*cont).push_front(value);
    return *this;
}

template <typename Container>
constexpr front_insert_iterator<Container>& front_insert_iterator<Container>::operator=(typename Container::value_type&& value) {
    (*cont).push_front(std::move(value));
    return *this;
}

//insert_iterator
template <typename Container>
class insert_iterator {
    private:
        Container* cont;
        typename Container::iterator it;
    public:
       insert_iterator(Container& c, typename Container::iterator i): cont{&c}, it{i} {}
       
       constexpr insert_iterator& operator=(const typename Container::value_type& value);
       constexpr insert_iterator& operator=(typename Container::value_type&& value );
       
       constexpr insert_iterator& operator*() { return *this; }
       constexpr insert_iterator& operator++() { return *this; }
       constexpr insert_iterator& operator++(int) { return *this; }
};

template <typename Container>
constexpr insert_iterator<Container>& insert_iterator<Container>::operator=(const typename Container::value_type& value) {
    it = cont->insert(it,value); 
    ++it;
    return *this;
}

template <typename Container>
constexpr insert_iterator<Container>& insert_iterator<Container>::operator=(typename Container::value_type&& value) {
    it = cont->insert(it,std::move(value)); 
    ++it;   
    return *this;
}

//move_iterator
template <typename Iter>
class move_iterator {
    private:
        Iter current;
    public:
        move_iterator() {}
        explicit move_iterator(Iter x) : current{std::move(x)} {}
        template<typename  U>
        move_iterator(const move_iterator<U>& other) : current{other.base()} {}
        
        template<typename U>
        move_iterator& operator=(const move_iterator<U>& other);

        constexpr const Iter& base() const& noexcept { return current; }
        constexpr Iter base() && { return std::move(current); }

        typename Iter::value_type&& operator*() const { return std::move(*current); }
        Iter operator->() const { return current; }

        constexpr typename Iter::value_type&& operator[](std::ptrdiff_t n) const { return std::move(current[n]); }
        move_iterator& operator++(); 
        move_iterator& operator--();
        move_iterator operator++(int);
        move_iterator operator--(int);
        move_iterator operator+(std::ptrdiff_t n) const { return move_iterator(current + n); }
        move_iterator operator-(std::ptrdiff_t n) const { return move_iterator(current - n); }
        move_iterator& operator+=(std::ptrdiff_t n) { current += n; return *this; }
        move_iterator& operator-=(std::ptrdiff_t n) { current -= n; return *this; }

};

template <typename Iter>
template<typename U>
move_iterator<Iter>& move_iterator<Iter>::operator=(const move_iterator<U>& other) {
    current = other.base();
    return *this;
}

template <typename Iter>
move_iterator<Iter>& move_iterator<Iter>::operator++() {
    ++current;
    return *this;
} 

template <typename Iter>
move_iterator<Iter>& move_iterator<Iter>::operator--() {
    --current;
    return *this;
} 

template <typename Iter>
move_iterator<Iter> move_iterator<Iter>::operator++(int) {
    auto tmp = *this;
    ++current;
    return tmp;
}


template <typename Iter>
move_iterator<Iter> move_iterator<Iter>::operator--(int) {
    auto tmp = *this;
    --current;
    return tmp;
}

template<class Iter1, class Iter2>
bool operator==(const move_iterator<Iter1>& lhs,const move_iterator<Iter2>& rhs) 
{ return lhs.base() == rhs.base(); }
       
template<class Iter1, class Iter2>
bool operator!=(const move_iterator<Iter1>& lhs,const move_iterator<Iter2>& rhs) 
{ return !(lhs == rhs); }
        
template<class Iter1, class Iter2>
bool operator<(const move_iterator<Iter1>& lhs,const move_iterator<Iter2>& rhs) 
{ return lhs.base() < rhs.base(); }

template<class Iter1, class Iter2>
bool operator>(const move_iterator<Iter1>& lhs,const move_iterator<Iter2>& rhs) 
{ return rhs < lhs; }
 
template<class Iter1, class Iter2>
bool operator<=(const move_iterator<Iter1>& lhs,const move_iterator<Iter2>& rhs) 
{ return !(rhs < lhs); }
        
template<class Iter1, class Iter2>
bool operator>=(const move_iterator<Iter1>& lhs,const move_iterator<Iter2>& rhs) 
{ return !(lhs < rhs); }

template<class Iter>
constexpr move_iterator<Iter> operator+(std::ptrdiff_t n, const move_iterator<Iter>& it) 
{ return it + n; }

template< class Iter1, class Iter2 >
auto operator-(const move_iterator<Iter1>& lhs, const move_iterator<Iter2>& rhs) -> decltype(lhs.base() - rhs.base()) {
    return lhs.base() - rhs.base();
}

template< class Iter >
move_iterator<Iter> my_make_move_iterator(Iter i) {
    return move_iterator(std::move(i));
}

#endif