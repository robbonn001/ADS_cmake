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
  explicit StackOnList(size_t size) : size_(size) {}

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
    return data_.front()->data_;
  }
  bool isEmpty() const noexcept { return data_.isEmpty(); }
  bool isFull() const noexcept { return size_ == data_.size(); }
};
