// Copyright 2026 Igor
#pragma once
#include <stdexcept>
#include <string>
#include <utility>

#include "../LibList/List.h"
#include "../LibVector/Vector.h"
#include "Lexem.h"
#include "ParserMathExpression.h"

class MathExpression {
  using ExecutionType = double (*)(double, double);
  // List<Lexem> query_;
  List<Lexem> polish_record_;
  Vector<std::pair<std::string, double>> variables_;
  Vector<std::pair<std::string, ExecutionType>> function_;
  Vector<std::pair<char, ExecutionType>> operations_;
  ParserMathExpression parser_;

 public:
  MathExpression(std::string expression)
      : function_({{"sin(", &mySin},
                   {"cos(", &myCos},
                   {"tg(", &myTg},
                   {"ctg(", &myCtg},
                   {"lg(", &myLg},
                   {"abs(", &myAbs}}),
        operations_({{'+', &myAdd},
                     {'-', &mySub},
                     {'*', &myMul},
                     {'/', &myDec},
                     {'^', &myPow}}),
        parser_(std::move(expression), function_, operations_) {
    parser_.parse();

    if (checkCorrect(parser_.getLexems())) {
      createPolishRecord(parser_.getLexems());
    }
  }

  // Надо написать через Тейлора, пока заглушки
  static double mySin(double x, double e = 0) { return std::sin(x); }
  static double myCos(double x, double e = 0) { return std::cos(x); }
  static double myTg(double x, double e = 0) { return 1; }
  static double myCtg(double x, double e = 0) { return 2; }
  static double myLg(double x, double e = 0) { return std::log(x); }
  static double myAbs(double x, double e = 0) { return std::abs(x); }

  static double myAdd(double x, double y) { return x + y; }
  static double mySub(double x, double y) { return x - y; }
  static double myMul(double x, double y) { return x * y; }
  static double myDec(double x, double y) { return x / y; }
  static double myPow(double x, double y) { return std::pow(x, y); }
  static double myUnar(double x) { return -x; }

  // Пример функция для вызова функции по имени
  double callFunction(const std::string& name, double arg) {
    for (size_t i = 0; i < function_.size(); ++i) {
      if (function_[i].first == name) {
        return function_[i].second(arg, 0);
      }
    }
    throw std::invalid_argument("Неизвестная функция: " + name);
  }

  bool checkCorrect(List<Lexem>& lexems);
  void createPolishRecord(const List<Lexem>& lexems);
  void setVariable(const std::string& name, double value) {
    for (size_t i = 0; i < variables_.size(); ++i) {
      if (variables_[i].first == name) {
        variables_[i].second = value;
        return;
      }
    }
    variables_.pushBack(std::make_pair(name, value));
  }
  void calculate();
};
