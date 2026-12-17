// Copyright 2026 Igor
#pragma once
#include <stdexcept>
#include <utility>

template <class T>
class Stack {
  T* data_;
  size_t size_;
  int top_;

 public:
  Stack();
  explicit Stack(size_t size);
  Stack(const Stack<T>& other);
  Stack(Stack<T>&& other) noexcept;
  ~Stack();

  void push(const T& elem);
  T pop();
  T& top();
  bool isEmpty() const noexcept;
  bool isFull() const noexcept;

  Stack<T>& operator=(const Stack<T>& other);
  Stack<T>& operator=(Stack<T>&& other) noexcept;

  template <class U>
  friend void swap(Stack<U>& first, Stack<U>& second) noexcept;
};

template <class T>
inline Stack<T>::Stack() : size_(0), top_(-1), data_(nullptr) {}

template <class T>
inline Stack<T>::Stack(size_t size)
    : size_(size), top_(-1), data_(new T[size]()) {}

template <class T>
inline Stack<T>::Stack(const Stack<T>& other)
    : size_(other.size_), top_(other.top_), data_(new T[other.size_]()) {
  for (size_t i = 0; i < size_; ++i) data_[i] = other.data_[i];
}

template <class T>
inline Stack<T>::Stack(Stack<T>&& other) noexcept
    : size_(0), top_(-1), data_(nullptr) {
  swap(*this, other);
}

template <class T>
inline Stack<T>::~Stack() {
  if (data_) {
    delete[] data_;
  }
}

template <class T>
inline void Stack<T>::push(const T& elem) {
  if (isFull()) throw std::logic_error("Stack is full!");
  data_[++top_] = elem;
}

template <class T>
inline T Stack<T>::pop() {
  if (isEmpty()) throw std::logic_error("Stack is empty!");
  return data_[top_--];
}

template <class T>
inline T& Stack<T>::top() {
  if (isEmpty()) throw std::logic_error("Stack is empty!");
  return data_[top_];
}

template <class T>
inline bool Stack<T>::isEmpty() const noexcept {
  return top_ == -1;
}

template <class T>
inline bool Stack<T>::isFull() const noexcept {
  return top_ == size_ - 1;
}

template <class T>
inline Stack<T>& Stack<T>::operator=(const Stack<T>& other) {
  if (this != &other) {
    Stack temp(other);
    swap(*this, temp);
  }
  return (*this);
}

template <class T>
Stack<T>& Stack<T>::operator=(Stack<T>&& other) noexcept {
  if (this != &other) {
    Stack<T> temp(std::move(other));
    swap(*this, temp);
  }
  return (*this);
}

template <class U>
inline void swap(Stack<U>& first, Stack<U>& second) noexcept {
  using std::swap;
  swap(first.data_, second.data_);
  swap(first.size_, second.size_);
  swap(first.top_, second.top_);
}
