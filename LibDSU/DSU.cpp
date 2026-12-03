// Copyright 2026 Igor
#include "DSU.h"

#include <utility>

size_t DSU::find_recursive(size_t index) noexcept {
  if (index == parent_[index]) {
    return index;
  }
  size_t parent = find_recursive(parent_[index]);
  parent_[index] = parent;
  return parent;
}

DSU::DSU(size_t size)
    : size_(size), parent_(new uint64_t[size]), rank_(new uint64_t[size]()) {
  for (size_t i = 0; i < size; ++i) {
    parent_[i] = i;
  }
}

DSU::DSU(const DSU& other)
    : size_(other.size_),
      parent_(new uint64_t[other.size_]),
      rank_(new uint64_t[other.size_]()) {
  for (size_t i = 0; i < size_; ++i) {
    parent_[i] = other.parent_[i];
  }
}

DSU::DSU(DSU&& other) noexcept : size_(0), parent_(nullptr), rank_(nullptr) {
  swap(*this, other);
}

DSU::~DSU() {
  delete[] parent_;
  delete[] rank_;
}

size_t DSU::getSize() const noexcept { return size_; }

size_t DSU::find(size_t elem) {
  if (elem == 0 || elem > size_) {
    throw std::out_of_range("Elem is out of range!");
  }
  return find_recursive(elem - 1) + 1;
}

void DSU::join(size_t left, size_t right) {
  size_t left_parent_index = find(left) - 1;
  size_t right_parent_index = find(right) - 1;
  if (rank_[left_parent_index] >= rank_[right_parent_index]) {
    rank_[left_parent_index]++;
    parent_[right_parent_index] = left_parent_index;
  } else {
    parent_[left_parent_index] = right_parent_index;
    rank_[right_parent_index]++;
  }
}

DSU& DSU::operator=(const DSU& other) {
  if (this != &other) {
    DSU temp(other);
    swap(*this, temp);
  }
  return *this;
}

DSU& DSU::operator=(DSU&& other) noexcept {
  if (this != &other) {
    DSU temp(std::move(other));
    swap(*this, temp);
  }
  return *this;
}

void DSU::swap(DSU& first, DSU& second) {
  using std::swap;
  swap(first.size_, second.size_);
  swap(first.parent_, second.parent_);
  swap(first.rank_, second.rank_);
}
