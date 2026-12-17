// Copyright 2026 Igor
#pragma once
#include <stdexcept>
#include <string>
#include <utility>

#include "../LibList/List.h"
#include "../LibVector/Vector.h"
#include "Lexem.h"

class ParserMathExpression {
  using ExecutionType = double (*)(double, double);
  std::string expression_;
  List<Lexem> lexems_;
  const Vector<std::pair<std::string, ExecutionType>>& functions_;
  const Vector<std::pair<char, ExecutionType>>& operations_;

 public:
  ParserMathExpression(
      std::string expression,
      const Vector<std::pair<std::string, ExecutionType>>& functions,
      const Vector<std::pair<char, ExecutionType>>& operations)
      : expression_(std::move(expression)),
        functions_(functions),
        operations_(operations) {}
  void parse(Vector<std::pair<std::string, double>>& variables);
  std::string& getExpression() { return expression_; }
  List<Lexem>& getLexems() { return lexems_; }

 private:
  bool isLetter(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
  }
  bool isDigit(char c) { return (c >= '0' && c <= '9'); }
  bool isOperation(char c);
  bool isOpenBracket(char c) { return c == '('; }
  bool isCloseBracket(char c) { return c == ')'; }
  bool isFunction(const std::string& str);

  size_t parseDigit(size_t startIndex);
  size_t parseVarOrFunction(size_t startIndex,
                            Vector<std::pair<std::string, double>>& variables);
  void parseOperation(size_t index);
};
