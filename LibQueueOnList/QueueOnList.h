// Copyright 2026 Igor
#pragma once
#include <stdexcept>
#include <utility>

#include "../LibList/List.h"

template <class T>
class QueueOnList {
  List<T> data_;
  size_t size_;

 public:
  explicit QueueOnList(size_t size) : size_(size) {}

  size_t size() const noexcept { return size_; }
  size_t count() const noexcept { return data_.size(); }
  bool isFull() const noexcept { return count() == size_; }
  bool isEmpty() const noexcept { return count() == 0; }

  T& front() {
    if (isEmpty()) throw std::out_of_range("Queue is empty!");
    return data_.front()->data_;
  }
  T& back() {
    if (isEmpty()) throw std::out_of_range("Queue is empty!");
    return data_.back()->data_;
  }
  T pop() {
    if (isEmpty()) throw std::out_of_range("Queue is empty!");
    return data_.pop_front();
  }
  void push(const T& elem) {
    if (isFull()) throw std::out_of_range("Queue is full!");
    data_.push_back(elem);
  }
};
