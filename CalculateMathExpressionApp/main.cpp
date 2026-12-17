// Copyright 2026 Igor
#include <iostream>
#include <limits>
#include <string>

#include "MathExpression.h"

void clearInput() {
  std::cin.clear();
  std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void printState(const std::string& rawExpr, const MathExpression* expr) {
  std::cout << "\n========================================\n";
  std::cout << "Current expression:\n";
  if (expr == nullptr) {
    std::cout << "  [not set]\n";
  } else {
    std::cout << "  " << rawExpr << "\n\n";
    std::cout << "Variables and values:\n";
    const auto& vars = expr->getVariables();
    if (vars.size() == 0) {
      std::cout << "  [no variables]\n";
    } else {
      for (size_t i = 0; i < vars.size(); ++i) {
        std::cout << "  " << vars[i].first << " = " << vars[i].second;
        if (i + 1 < vars.size()) {
          std::cout << ", ";
        }
      }
      std::cout << "\n";
    }
  }
  std::cout << "========================================\n";
}

int main() {
  MathExpression* expr = nullptr;
  std::string currentExprStr;
  int choice = -1;

  while (choice != 0) {
    printState(currentExprStr, expr);
    std::cout << "Menu:\n"
              << "1. Create new expression\n"
              << "2. Set variables\n"
              << "3. Calculate expression value\n"
              << "0. Exit\n"
              << "Select an option: ";

    if (!(std::cin >> choice)) {
      clearInput();
      std::cout << "Error: please enter a valid menu number.\n";
      continue;
    }
    clearInput();

    if (choice == 1) {
      std::cout << "Enter expression: ";
      std::string input;
      std::getline(std::cin, input);

      try {
        MathExpression* newExpr = new MathExpression(input);
        delete expr;
        expr = newExpr;
        currentExprStr = input;
        std::cout << "Expression parsed successfully!\n";
      } catch (const std::exception& e) {
        std::cout << "Error parsing expression: " << e.what() << "\n";
      }

    } else if (choice == 2) {
      if (expr == nullptr) {
        std::cout << "Please create an expression first (option 1).\n";
        continue;
      }
      const auto& vars = expr->getVariables();
      if (vars.size() == 0) {
        std::cout << "There are no variables in this expression.\n";
        continue;
      }

      for (size_t i = 0; i < vars.size(); ++i) {
        double val = 0.0;
        while (true) {
          std::cout << "Enter value for " << vars[i].first << ": ";
          if (std::cin >> val) {
            expr->setVariableValue(vars[i].first, val);
            clearInput();
            break;
          }
          clearInput();
          std::cout << "Invalid number, please try again.\n";
        }
      }

    } else if (choice == 3) {
      if (expr == nullptr) {
        std::cout << "Please create an expression first (option 1).\n";
        continue;
      }
      try {
        double res = expr->calculate();
        std::cout << "\n>>> Result: " << res << "\n";
      } catch (const std::exception& e) {
        std::cout << "Error calculating expression: " << e.what() << "\n";
      }

    } else if (choice != 0) {
      std::cout << "Unknown menu option.\n";
    }
  }

  delete expr;
  return 0;
}
