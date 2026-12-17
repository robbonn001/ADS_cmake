// Copyright 2026 Igor
#pragma once
#include <stdexcept>
#include <string>
#include <utility>

enum class LexemType {
  UNKNOWN,
  VAR,
  CONST,
  OPERATION,
  FUNCTION,
  OPEN_BRACKET,
  CLOSE_BRACKET,
  UNARY_OPERATION,
};

struct Lexem {
  std::string str_;
  LexemType type_;
  int priority_;
  double var_;
  size_t index_;

  Lexem()
      : str_(""), type_(LexemType::UNKNOWN), priority_(0), var_(0), index_(0) {}
  Lexem(std::string str, LexemType type, size_t index, int priority = 0,
        double var = 0)
      : str_(std::move(str)),
        type_(type),
        priority_(priority),
        var_(var),
        index_(index) {}
};
