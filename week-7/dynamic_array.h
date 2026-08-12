//
// Created by dza02 on 10/26/2022.
//

#ifndef LESSON_2022_DYNAMIC_ARRAY_H
#define LESSON_2022_DYNAMIC_ARRAY_H

#include <iostream>

template <typename T>
class dynamic_array {
public:
    using value_type = T;
    using reference = T&;
    using const_reference = const T&;

    using iterator = T*;
    using const_iterator = const T*;

    explicit dynamic_array(std::size_t cap):
            begin_{allocate_(cap) },
            end_{ begin_ },
            last_{ begin_ + cap }
    {}

    dynamic_array() :
            dynamic_array{DEF_CAP}
    {}

    dynamic_array(const dynamic_array& other):
            dynamic_array{other.capacity()}
    {
        for (const auto& obj : other)
            push_back(obj);
    }

    dynamic_array& operator=(const dynamic_array& other){
        if (&other == this) return *this;
        if (other.capacity() != capacity()){
            auto data = allocate_(other.capacity());
            construct_(data, other);
            begin_ = std::move(data);
            destroy_(other);
        }
        begin_ = std::move(other);
        end_ = begin_ + other.size();
        return *this;
    }


    dynamic_array(dynamic_array&& other):
            dynamic_array{other.capacity()}
    {
        std::swap(begin_, other.begin_);
        std::swap(end_, other.end_);
        std::swap(last_, other.last_);
    }

    dynamic_array& operator=(dynamic_array&& other)
    {
        if (this == &other) return *this;

        std::swap(begin_, other.begin_);
        std::swap(end_, other.end_);
        std::swap(last_, other.last_);

        other.clear();

        return *this;
    }

    ~dynamic_array() noexcept {
        destroy_(begin_);
        deallocate_(begin_);
    }

    void clear(){
        destroy_(begin_);
        end_ = begin_;
    }

    void push_back(const T& obj){
        adjust_capacity_();
        construct_(end_, obj);
        ++end_;
    }

    void push_back(T&& obj){
        adjust_capacity_();
        construct_(end_, std::move(obj));
        ++end_;
    }

    iterator insert(const_iterator pos, const T& value) {
        adjust_capacity_();
        if (pos == end_) {
            construct_(end_, std::move(value));
            return end_++;
        }

        auto iter = const_cast<iterator>(pos);

        std::copy(iter, end_, iter + 1);
        construct_(iter, std::move(value));
        ++end_;
        return iter;
    }

    iterator insert(const_iterator pos, T&& value) {
        adjust_capacity_();
        if (pos == end_) {
            construct_(end_, std::move(value));
            return end_++;
        }

        auto iter = const_cast<iterator>(pos);

        std::copy(iter, end_, iter + 1);
        construct_(iter, std::move(value));
        ++end_;
        return iter;
    }

    iterator erase(iterator pos) {
        destroy_(pos);
        std::move(pos + 1, end_, pos);
        destroy_(end_);
        end_--;
        return pos;
    }

    iterator erase(const_iterator pos) {
        auto iter = const_cast<iterator>(pos);
        return erase(iter);
    }

    iterator erase(iterator first, iterator last) {
        for (auto iter = first; iter != last; iter++) {
            destroy_(iter);
        }
        std::move(last, end_, first);
        for (auto i = 0; i < last - first; i++) {
            destroy_(end_);
            end_--;
        }
        return first;
    }

    iterator erase(const_iterator first, const_iterator last) {
        auto first_iter = const_cast<iterator>(first);
        auto last_iter = const_cast<iterator>(last);
        return erase(first_iter, last_iter);
    }

    std::size_t capacity() const {
        return (std::size_t)(last_ - begin_);
    }

    std::size_t size() const {
        return (std::size_t)(end_ - begin_);
    }

    bool empty() const {
        return end_ == begin_;
    }

    T* data() {
        return begin_;
    }

    T& operator[](std::size_t index){
        return *(begin_ + index);
    }

    const T& operator[](std::size_t index) const {
        return *(begin_ + index);
    }

    iterator begin() {
        return begin_;
    }

    iterator end() {
        return end_;
    }

    const_iterator begin() const {
        return begin_;
    }

    const_iterator end() const {
        return end_;
    }

private:
    T* begin_;
    T* end_;
    T* last_;

    const static auto DEF_CAP{1};

    void adjust_capacity_(std::size_t how_many=1){
        auto new_capacity{capacity() };
        while ((size() + how_many) > new_capacity){
            new_capacity *= 2;
        }
        if (new_capacity != capacity()){
            auto data = allocate_(new_capacity);
            std::copy(begin_, end_, data);
            destroy_(begin_);

            auto old_size{size()};

            begin_ = data;
            end_ = data + old_size;
            last_ = begin_ + new_capacity;
        }
    }

    T* allocate_(std::size_t n=1){
        return static_cast<T*>( operator new[](sizeof(T) * n) );
    }

    void construct_(T* location, const T& arg){
        new (location) T{arg};
    }

    void construct_(T* location, T&& arg) {
        new (location) T{std::move(arg)};
    }

    void deallocate_(T* ptr) {
        operator delete[](ptr);
    }

    void destroy_(T* location) {
        location->~T();
    }
};


#endif //LESSON_2022_DYNAMIC_ARRAY_H