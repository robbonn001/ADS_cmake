// Copyright 2026 Igor
#include "MathExpression.h"

#include <string>
#include <utility>

double MathExpression::myAbs(double x, double e) { return x < 0.0 ? -x : x; }

double MathExpression::reduceAngle(double x) {
  int64_t k = static_cast<int64_t>(x / TWO_PI);
  return x - k * TWO_PI;
}

double MathExpression::mySin(double x, double e) {
  x = reduceAngle(x);
  double term = x;
  double sum = term;
  int n = 1;
  while (myAbs(term, e) > e) {
    term = -term * x * x / ((2 * n) * (2 * n + 1));
    sum += term;
    ++n;
  }
  return sum;
}

double MathExpression::myCos(double x, double e) {
  x = reduceAngle(x);
  double term = 1.0;
  double sum = term;
  int n = 1;
  while (myAbs(term, e) > e) {
    term = -term * x * x / ((2 * n - 1) * (2 * n));
    sum += term;
    ++n;
  }
  return sum;
}

double MathExpression::myTg(double x, double e) {
  double cosVal = myCos(x, e);
  if (myAbs(cosVal, e) < e) {
    throw std::domain_error("tg(x) is undefined: cos(x) == 0");
  }
  return mySin(x, e) / cosVal;
}

double MathExpression::myCtg(double x, double e) {
  double sinVal = mySin(x, e);
  if (myAbs(sinVal, e) < e) {
    throw std::domain_error("ctg(x) is undefined: sin(x) == 0");
  }
  return myCos(x, e) / sinVal;
}

double MathExpression::myLn(double x, double e) {
  if (x <= 0.0) {
    throw std::domain_error("Logarithm is undefined for x <= 0");
  }
  static constexpr double E_CONST = 2.71828182845904523536;
  int powerOfE = 0;

  // Приводим x к интервалу [0.5, 2.0] для быстрой сходимости ряда
  while (x > 2.0) {
    x /= E_CONST;
    ++powerOfE;
  }
  while (x < 0.5) {
    x *= E_CONST;
    --powerOfE;
  }

  double y = (x - 1.0) / (x + 1.0);
  double y2 = y * y;
  double term = y;
  double sum = term;
  int k = 3;

  while (myAbs(term, e) > e) {
    term *= y2;
    sum += term / k;
    k += 2;
  }
  return 2.0 * sum + powerOfE;
}

double MathExpression::myLg(double x, double e) {
  static constexpr double LN_10 = 2.30258509299404568402;
  return myLn(x, e) / LN_10;
}

double MathExpression::myExp(double t, double e) {
  double term = 1.0;
  double sum = term;
  int n = 1;
  while (myAbs(term, e) > e) {
    term = term * t / n;
    sum += term;
    ++n;
  }
  return sum;
}

double MathExpression::myPow(double x, double y) {
  if (y == 0.0) {
    return 1.0;
  }
  if (x == 0.0) {
    if (y < 0.0) {
      throw std::domain_error("Division by zero in pow(0, negative)");
    }
    return 0.0;
  }

  // Проверяем, является ли показатель степени целым числом (важно для x < 0,
  // например (-2)^3)
  int64_t intY = static_cast<int64_t>(y);
  if (myAbs(y - intY, EPS) < EPS) {
    double res = 1.0;
    double base = x;
    int64_t exp = intY < 0 ? -intY : intY;
    // Быстрое возведение в целую степень
    while (exp > 0) {
      if (exp % 2 == 1) {
        res *= base;
      }
      base *= base;
      exp /= 2;
    }
    return intY < 0 ? 1.0 / res : res;
  }

  if (x < 0.0) {
    throw std::domain_error("Negative base with fractional exponent");
  }

  return myExp(y * myLn(x, EPS), EPS);
}

double MathExpression::executeFunction(const std::string& name, double x) {
  for (size_t i = 0; i < functions_.size(); ++i) {
    if (functions_[i].first == name) {
      return functions_[i].second(x, EPS);
    }
  }
  throw std::invalid_argument("Unknown function: " + name);
}

double MathExpression::executeOperation(char name, double x, double y) {
  for (size_t i = 0; i < operations_.size(); ++i) {
    if (operations_[i].first == name) {
      return operations_[i].second(x, y);
    }
  }
  throw std::invalid_argument("Unknown operation: " + std::string(1, name));
}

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
        next->priority_ = 4;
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
    if (iter->type_ == LexemType::OPEN_BRACKET ||
        iter->type_ == LexemType::FUNCTION) {
      if (next->type_ == LexemType::CLOSE_BRACKET) {
        throw std::invalid_argument(
            "Invalid expression: empty brackets at index " +
            std::to_string(next->index_));
      }
    }
    if (next->type_ == LexemType::CLOSE_BRACKET &&
        (iter->type_ == LexemType::OPERATION ||
         iter->type_ == LexemType::UNARY_OPERATION)) {
      throw std::invalid_argument(
          "Invalid expression: operation before closing bracket at index " +
          std::to_string(next->index_));
    }
    if ((iter->type_ == LexemType::CONST || iter->type_ == LexemType::VAR ||
         iter->type_ == LexemType::CLOSE_BRACKET) &&
        (next->type_ == LexemType::OPEN_BRACKET ||
         next->type_ == LexemType::FUNCTION ||
         next->type_ == LexemType::CONST || next->type_ == LexemType::VAR)) {
      throw std::invalid_argument(
          "Invalid expression: missing operation between operands at index " +
          std::to_string(next->index_));
    }
  }
  return true;
}

void MathExpression::createPolishRecord(const List<Lexem>& lexems) {
  StackOnList<Lexem> stack(lexems.size());
  for (auto& lexem : lexems) {
    if (lexem.type_ == LexemType::CONST || lexem.type_ == LexemType::VAR) {
      if (lexem.type_ == LexemType::VAR) {
        setVariableValue(lexem.str_, 0);
      }
      polish_record_.push_back(lexem);
    } else if (lexem.type_ == LexemType::FUNCTION ||
               lexem.type_ == LexemType::OPEN_BRACKET) {
      stack.push(lexem);
    } else if (lexem.type_ == LexemType::OPERATION ||
               lexem.type_ == LexemType::UNARY_OPERATION) {
      while (!stack.isEmpty() && stack.top().priority_ > lexem.priority_) {
        polish_record_.push_back(stack.pop());
      }
      stack.push(lexem);
    } else if (lexem.type_ == LexemType::CLOSE_BRACKET) {
      if (stack.isEmpty()) {
        throw std::invalid_argument(
            "Invalid expression: mismatched brackets at index " +
            std::to_string(lexem.index_));
      }
      while (!stack.isEmpty() && stack.top().type_ != LexemType::OPEN_BRACKET &&
             stack.top().type_ != LexemType::FUNCTION) {
        polish_record_.push_back(stack.pop());
      }
      if (!stack.isEmpty() && stack.top().type_ == LexemType::OPEN_BRACKET) {
        stack.pop();
      } else if (!stack.isEmpty() && stack.top().type_ == LexemType::FUNCTION) {
        polish_record_.push_back(stack.pop());
      }
    }
  }
  if (!stack.isEmpty()) {
    throw std::invalid_argument(
        "Invalid expression: mismatched brackets or functions");
  }
}

void MathExpression::setVariableValue(const std::string& name, double value) {
  for (size_t i = 0; i < variables_.size(); ++i) {
    if (variables_[i].first == name) {
      variables_[i].second = value;
      return;
    }
  }
  variables_.pushBack(std::make_pair(name, value));
}

double MathExpression::calculate() {
  StackOnList<Lexem> stack(polish_record_.size());
  for (auto& lexem : polish_record_) {
    if (lexem.type_ == LexemType::CONST || lexem.type_ == LexemType::VAR) {
      stack.push(lexem);
    } else if (lexem.type_ == LexemType::OPERATION) {
      auto right = stack.pop();
      auto left = stack.pop();
      if (right.type_ == LexemType::VAR) {
        right.var_ = getVariableValue(right.str_);
      }
      if (left.type_ == LexemType::VAR) {
        left.var_ = getVariableValue(left.str_);
      }
      if (lexem.str_ == "/" && right.var_ == 0) {
        throw std::invalid_argument("Division by zero");
      }
      if (lexem.str_ == "^" && left.var_ == 0 && right.var_ <= 0) {
        throw std::invalid_argument(
            "Invalid operation: zero to the power of zero or negative");
      }
      double result = executeOperation(lexem.str_[0], left.var_, right.var_);
      stack.push(Lexem(std::to_string(result), LexemType::CONST, 0, 0, result));
    } else if (lexem.type_ == LexemType::UNARY_OPERATION) {
      auto operand = stack.pop();
      if (operand.type_ == LexemType::VAR) {
        operand.var_ = getVariableValue(operand.str_);
      }
      double result = myUnar(operand.var_);
      stack.push(Lexem(std::to_string(result), LexemType::CONST, 0, 0, result));
    } else if (lexem.type_ == LexemType::FUNCTION) {
      auto operand = stack.pop();
      if (operand.type_ == LexemType::VAR) {
        operand.var_ = getVariableValue(operand.str_);
      }
      double result = executeFunction(lexem.str_, operand.var_);
      stack.push(Lexem(std::to_string(result), LexemType::CONST, 0, 0, result));
    }
  }
  result_ = stack.pop().var_;
  return result_;
}

double MathExpression::getVariableValue(const std::string& name) {
  for (size_t i = 0; i < variables_.size(); ++i) {
    if (variables_[i].first == name) {
      return variables_[i].second;
    }
  }
  throw std::invalid_argument("Неизвестная переменная: " + name);
}
