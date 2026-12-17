// Copyright 2026 Igor
#include "ParserMathExpression.h"

void ParserMathExpression::parse(Vector<std::pair<std::string, double>>& variables) {
  if (expression_.empty()) {
    throw std::invalid_argument("Empty expression");
  }
  Lexem temp;
  bool timeToCheckStart = true;
  lexems_.push_back(Lexem("", LexemType::OPEN_BRACKET, 0));
  for (size_t i = 0; i < expression_.length(); ++i) {
    if (expression_[i] == ' ') {
      continue;
    } else if (isLetter(expression_[i])) {
      i = parseVarOrFunction(i, variables);
    } else if (isDigit(expression_[i])) {
      i = parseDigit(i);
    } else if (isOperation(expression_[i])) {
      parseOperation(i);
    } else if (isOpenBracket(expression_[i])) {
      lexems_.push_back(
          Lexem(std::string(1, expression_[i]), LexemType::OPEN_BRACKET, i));
    } else if (isCloseBracket(expression_[i])) {
      lexems_.push_back(
          Lexem(std::string(1, expression_[i]), LexemType::CLOSE_BRACKET, i));
    } else {
      throw std::invalid_argument(
          "Invalid character in expression: " + std::string(1, expression_[i]) +
          " at index " + std::to_string(i));
    }
  }
  lexems_.push_back(Lexem("", LexemType::CLOSE_BRACKET, expression_.length()-1));
}

bool ParserMathExpression::isOperation(char c) {
  for (size_t i = 0; i < operations_.size(); ++i) {
    if (operations_[i].first == c) {
      return true;
    }
  }
  return false;
}

bool ParserMathExpression::isFunction(const std::string& str) {
  for (size_t i = 0; i < functions_.size(); ++i) {
    if (functions_[i].first == str) {
      return true;
    }
  }
  return false;
}

size_t ParserMathExpression::parseDigit(size_t startIndex) {
  char buff[50];
  size_t buff_index = 0;
  bool isAlreadyDot = false;
  size_t j = startIndex;
  for (; j < expression_.length(); ++j) {
    if (isDigit(expression_[j])) {
      buff[buff_index++] = expression_[j];
    } else if (expression_[j] == '.') {
      if (isAlreadyDot) {
        throw std::invalid_argument(
            "Invalid number format: multiple decimal points at index " +
            std::to_string(j));
      }
      isAlreadyDot = true;
      buff[buff_index++] = expression_[j];
    } else {
      break;
    }
  }
  if (buff[buff_index - 1] == '.') {
    throw std::invalid_argument(
        "Invalid number format: ends with decimal point at index " +
        std::to_string(j));
  }
  buff[buff_index] = '\0';
  double value = std::stod(buff);
  lexems_.push_back(Lexem(buff, LexemType::CONST, startIndex, 0, value));
  return j - 1;
}

size_t ParserMathExpression::parseVarOrFunction(size_t startIndex, Vector<std::pair<std::string, double>>& variables) {
  char buff[50];
  size_t buff_index = 0;
  size_t j = startIndex;
  for (; j < expression_.length(); ++j) {
    if (expression_[j] == ' ') {
      continue;
    }
    if (isOpenBracket(expression_[j])) {
      buff[buff_index++] = expression_[j++];
      break;
    }
    if (isLetter(expression_[j])) {
      buff[buff_index++] = expression_[j];
    } else {
      break;
    }
  }
  if (buff_index == 1) {
    variables.pushBack(std::make_pair(std::string(1, buff[0]), 0));
    lexems_.push_back(Lexem(std::string(1, buff[0]), LexemType::VAR, startIndex));
  } else {
    buff[buff_index] = '\0';
    std::string temp(buff);
    if (!isFunction(temp)) {
      throw std::invalid_argument("Unknown function: " + temp + " at index " +
                                  std::to_string(j));
    }
    lexems_.push_back(Lexem(temp, LexemType::FUNCTION, startIndex));
  }
  return j - 1;
}

void ParserMathExpression::parseOperation(size_t index) {
  int priority = 0;
  if (expression_[index] == '+' || expression_[index] == '-') {
    priority = 1;
  } else if (expression_[index] == '*' || expression_[index] == '/') {
    priority = 2;
  } else if (expression_[index] == '^') {
    priority = 3;
  }
  lexems_.push_back(Lexem(std::string(1, expression_[index]),
                          LexemType::OPERATION, index, priority));
}
