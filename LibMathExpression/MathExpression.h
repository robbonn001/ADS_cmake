// Copyright 2026 Igor
#pragma once
#include <stdexcept>
#include <string>
#include <utility>

#include "../LibList/List.h"
#include "../LibStackOnList/StackOnList.h"
#include "../LibVector/Vector.h"
#include "Lexem.h"
#include "ParserMathExpression.h"

class MathExpression {
  using ExecutionType = double (*)(double, double);
  List<Lexem> polish_record_;
  Vector<std::pair<std::string, double>> variables_;
  Vector<std::pair<std::string, ExecutionType>> functions_;
  Vector<std::pair<char, ExecutionType>> operations_;
  ParserMathExpression parser_;
  double result_;

 public:
  static constexpr double PI = 3.14159265358979323846;
  static constexpr double TWO_PI = 2.0 * PI;
  static constexpr double EPS = 1e-15;
  explicit MathExpression(std::string expression)
      : functions_({{"sin(", &mySin},
                    {"cos(", &myCos},
                    {"tg(", &myTg},
                    {"ctg(", &myCtg},
                    {"lg(", &myLg},
                    {"ln(", &myLn},
                    {"abs(", &myAbs},
                    {"exp(", &myExp}}),
        operations_({{'+', &myAdd},
                     {'-', &mySub},
                     {'*', &myMul},
                     {'/', &myDec},
                     {'^', &myPow}}),
        parser_(std::move(expression), functions_, operations_) {
    parser_.parse(variables_);

    if (checkCorrect(parser_.getLexems())) {
      createPolishRecord(parser_.getLexems());
    }
  }

  static double reduceAngle(double x);
  static double mySin(double x, double e);
  static double myCos(double x, double e);
  static double myTg(double x, double e);
  static double myCtg(double x, double e);
  static double myLg(double x, double e);
  static double myLn(double x, double e);
  static double myAbs(double x, double e);
  static double myExp(double t, double e);

  static double myAdd(double x, double y) { return x + y; }
  static double mySub(double x, double y) { return x - y; }
  static double myMul(double x, double y) { return x * y; }
  static double myDec(double x, double y) { return x / y; }
  static double myPow(double x, double y);
  static double myUnar(double x) { return -x; }

  double executeFunction(const std::string& name, double x);
  double executeOperation(char name, double x, double y);

  bool checkCorrect(List<Lexem>& lexems);
  void createPolishRecord(const List<Lexem>& lexems);
  void setVariableValue(const std::string& name, double value);
  double getVariableValue(const std::string& name);

  double calculate();
  double getResult() { return result_; }
  const Vector<std::pair<std::string, double>>& getVariables() const {
    return variables_;
  }
};
