// Copyright 2026 Igor
#include "MathExpression.h"

bool MathExpression::checkCorrect(List<Lexem>& lexems) {
  auto iter = lexems.begin();
  auto next = iter;
  ++next;
  for (; next != lexems.end(); ++iter, ++next) {
    if ((iter->type_ == LexemType::OPEN_BRACKET ||
         iter->type_ == LexemType::FUNCTION) &&
        next->type_ == LexemType::OPERATION) {
      if (next->str_ == "-") {
        next->type_ = LexemType::UNARY_OPERATION;
        continue;
      }
      throw std::invalid_argument(
          "Invalid expression: operation at the start at index " +
          std::to_string(next->index_));
    }
    if ((iter->type_ == LexemType::OPERATION ||
         iter->type_ == LexemType::UNARY_OPERATION) &&
        (next->type_ == LexemType::OPERATION ||
         next->type_ == LexemType::UNARY_OPERATION)) {
      throw std::invalid_argument(
          "Invalid expression: two operations together in a row at index " +
          std::to_string(next->index_));
    }
    if (next->type_ == LexemType::CLOSE_BRACKET &&
        (iter->type_ == LexemType::OPERATION || iter->type_ == LexemType::UNARY_OPERATION)) {
      throw std::invalid_argument(
          "Invalid expression: operation before closing bracket at index " +
          std::to_string(next->index_));
    }
  }
  return true;
}
