// Copyright 2026 Igor
#pragma once
#include <stdexcept>
#include <utility>

#include "../LibList/List.h"

template <class T>
class StackOnList {
  List<T> data_;
  size_t size_;

 public:
  explicit StackOnList(size_t size);
  StackOnList(const StackOnList<T>& other);
  StackOnList(StackOnList<T>&& other) noexcept;
  ~StackOnList() = default;

  void push(const T& elem) {
    if (isFull()) throw std::logic_error("Stack is full!");
    data_.push_front(elem);
  }
  T pop() {
    if (isEmpty()) throw std::logic_error("Stack is empty!");
    return data_.pop_front();
  }
  T& top() {
    if (isEmpty()) throw std::logic_error("Stack is empty!");
    return *data_.begin();
  }
  bool isEmpty() const noexcept { return data_.isEmpty(); }
  bool isFull() const noexcept { return size_ == data_.size(); }

  StackOnList<T>& operator=(const StackOnList<T>& other);
  StackOnList<T>& operator=(StackOnList<T>&& other) noexcept;

  template <class U>
  friend void swap(StackOnList<U>& first, StackOnList<U>& second) noexcept;
};

template <class T>
inline StackOnList<T>::StackOnList(size_t size) : size_(size) {}

template <class T>
inline StackOnList<T>::StackOnList(const StackOnList<T>& other)
    : size_(other.size_), data_(other.data_) {}

template <class T>
inline StackOnList<T>::StackOnList(StackOnList<T>&& other) noexcept : size_(0) {
  swap(*this, other);
}

template <class T>
inline StackOnList<T>& StackOnList<T>::operator=(const StackOnList<T>& other) {
  if (this != &other) {
    StackOnList temp(other);
    swap(*this, temp);
  }
  return (*this);
}

template <class T>
StackOnList<T>& StackOnList<T>::operator=(StackOnList<T>&& other) noexcept {
  if (this != &other) {
    StackOnList<T> temp(std::move(other));
    swap(*this, temp);
  }
  return (*this);
}

template <class U>
inline void swap(StackOnList<U>& first, StackOnList<U>& second) noexcept {
  using std::swap;
  swap(first.data_, second.data_);
  swap(first.size_, second.size_);
}
