// Copyright 2026 Igor
#pragma once
#include <iostream>
#include <utility>

class DSU {
  uint64_t* parent_;
  uint64_t* rank_;
  size_t size_;

  size_t find_recursive(size_t index) noexcept;

 public:
  explicit DSU(size_t size);
  DSU(const DSU& other);
  DSU(DSU&& other) noexcept;
  ~DSU();

  size_t getSize() const noexcept;
  size_t find(size_t elem);
  void join(size_t left, size_t right);

  DSU& operator=(const DSU& other);
  DSU& operator=(DSU&& other) noexcept;

  void swap(DSU& first, DSU& second);
};
