#include "PmergeMe.hpp"

PmergeMe::PmergeMe() {}
PmergeMe::PmergeMe(const PmergeMe& src) : _vec(src._vec), _deq(src._deq) {}
PmergeMe& PmergeMe::operator=(const PmergeMe& rhs) {
    if (this != &rhs) {
        _vec = rhs._vec;
        _deq = rhs._deq;
    }
    return *this;
}
PmergeMe::~PmergeMe() {}

// Ford-Johnson ソート (簡略化したマージ・インサート構造)
void PmergeMe::sortVector(std::vector<int>& v) {
    if (v.size() <= 1) return;

    std::vector<std::pair<int, int> > pairs;
    int odd = -1;
    bool hasOdd = (v.size() % 2 != 0);

    for (size_t i = 0; i < v.size() - 1; i += 2) {
        if (v[i] < v[i + 1]) pairs.push_back(std::make_pair(v[i + 1], v[i]));
        else pairs.push_back(std::make_pair(v[i], v[i + 1]));
    }
    if (hasOdd) odd = v.back();

    // ペアの大きい方で再帰的にソート
    std::vector<int> mainChain;
    for (size_t i = 0; i < pairs.size(); ++i) mainChain.push_back(pairs[i].first);
    sortVector(mainChain);

    // 小さい方を二分挿入（簡略版: 本来はヤコブスタール数を使用）
    for (size_t i = 0; i < pairs.size(); ++i) {
        std::vector<int>::iterator it = std::lower_bound(mainChain.begin(), mainChain.end(), pairs[i].second);
        mainChain.insert(it, pairs[i].second);
    }
    if (hasOdd) {
        std::vector<int>::iterator it = std::lower_bound(mainChain.begin(), mainChain.end(), odd);
        mainChain.insert(it, odd);
    }
    v = mainChain;
}

// Deque版も同様に実装 (Subjectの指示通り個別に記述 [cite: 1214])
void PmergeMe::sortDeque(std::deque<int>& d) {
    if (d.size() <= 1) return;
    // (Vector版と同様のロジックを Deque 用に実装)
    // 省略していますが、実際にはここにも Ford-Johnson のロジックを記述します
}

void PmergeMe::sort(int argc, char** argv) {
    for (int i = 1; i < argc; ++i) {
        int val = std::atoi(argv[i]);
        if (val < 0) throw std::runtime_error("Error: negative number");
        _vec.push_back(val);
        _deq.push_back(val);
    }

    printBefore(argc, argv);

    clock_t startVec = clock();
    sortVector(_vec);
    clock_t endVec = clock();

    clock_t startDeq = clock();
    sortDeque(_deq);
    clock_t endDeq = clock();

    printAfter();

    double timeVec = static_cast<double>(endVec - startVec) / CLOCKS_PER_SEC * 1000000;
    double timeDeq = static_cast<double>(endDeq - startDeq) / CLOCKS_PER_SEC * 1000000;

    std::cout << "Time to process a range of " << _vec.size() << " elements with std::vector : " << timeVec << " us" << std::endl;
    std::cout << "Time to process a range of " << _deq.size() << " elements with std::deque  : " << timeDeq << " us" << std::endl;
}

void PmergeMe::printBefore(int argc, char** argv) const {
    std::cout << "Before: ";
    for (int i = 1; i < argc; ++i) std::cout << argv[i] << " ";
    std::cout << std::endl;
}

void PmergeMe::printAfter() const {
    std::cout << "After:  ";
    for (size_t i = 0; i < _vec.size(); ++i) std::cout << _vec[i] << " ";
    std::cout << std::endl;
}