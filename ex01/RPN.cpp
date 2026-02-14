#include "RPN.hpp"

RPN::RPN() {}
RPN::RPN(const RPN& src) : _stack(src._stack) {}
RPN& RPN::operator=(const RPN& rhs) {
    if (this != &rhs) _stack = rhs._stack;
    return *this;
}
RPN::~RPN() {}

void RPN::calculate(const std::string& expression) {
    std::stringstream ss(expression);
    std::string token;

    while (ss >> token) {
        // トークンが演算子 (+, -, *, /) の場合 [cite: 1175]
        if (token == "+" || token == "-" || token == "*" || token == "/") {
            if (_stack.size() < 2) {
                std::cerr << "Error" << std::endl;
                return;
            }
            int b = _stack.top(); _stack.pop();
            int a = _stack.top(); _stack.pop();

            if (token == "+") _stack.push(a + b);
            else if (token == "-") _stack.push(a - b);
            else if (token == "*") _stack.push(a * b);
            else if (token == "/") {
                if (b == 0) {
                    std::cerr << "Error: Division by zero" << std::endl;
                    return;
                }
                _stack.push(a / b);
            }
        } 
        // トークンが数字の場合 (10未満の数字のみ) 
        else if (token.length() == 1 && std::isdigit(token[0])) {
            _stack.push(token[0] - '0');
        } 
        else {
            std::cerr << "Error" << std::endl;
            return;
        }
    }

    // 最終的にスタックに結果が1つだけ残っているか確認
    if (_stack.size() == 1) {
        std::cout << _stack.top() << std::endl;
    } else {
        std::cerr << "Error" << std::endl;
    }
}