#ifndef BITCOINEXCHANGE_HPP
# define BITCOINEXCHANGE_HPP

# include <iostream>
# include <fstream>
# include <sstream>
# include <string>
# include <map>
# include <algorithm>

class BitcoinExchange {
private:
    std::map<std::string, float> _data; // 日付をキーとするデータベース

public:
    BitcoinExchange();
    BitcoinExchange(const BitcoinExchange& src);
    BitcoinExchange& operator=(const BitcoinExchange& rhs);
    ~BitcoinExchange();

    void loadDatabase(const std::string& filename);
    void processInput(const std::string& filename);
    
    // バリデーション用ヘルパー
    bool isValidDate(const std::string& date) const;
    bool isValidValue(float value) const;
};

#endif