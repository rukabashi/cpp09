#ifndef RPN_HPP
# define RPN_HPP

# include <iostream>
# include <stack>
# include <string>
# include <sstream>

class RPN {
private:
    std::stack<int> _stack; // 計算用のスタック 

public:
    RPN();
    RPN(const RPN& src);
    RPN& operator=(const RPN& rhs);
    ~RPN();

    void calculate(const std::string& expression);
};

#endif