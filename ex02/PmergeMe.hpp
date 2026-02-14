#ifndef PMERGEME_HPP
# define PMERGEME_HPP

# include <iostream>
# include <vector>
# include <deque>
# include <string>
# include <algorithm>
# include <ctime>
# include <iomanip>

class PmergeMe {
private:
    std::vector<int> _vec;
    std::deque<int>  _deq;

public:
    PmergeMe();
    PmergeMe(const PmergeMe& src);
    PmergeMe& operator=(const PmergeMe& rhs);
    ~PmergeMe();

    void sort(int argc, char** argv);
    
    // Ford-Johnson アルゴリズムの実装（テンプレートを使用せず個別に実装することが推奨）
    void sortVector(std::vector<int>& v);
    void sortDeque(std::deque<int>& d);

    // ヘルパー
    void printBefore(int argc, char** argv) const;
    void printAfter() const;
};

#endif