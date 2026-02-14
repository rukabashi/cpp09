#include "BitcoinExchange.hpp"

BitcoinExchange::BitcoinExchange() {}
BitcoinExchange::BitcoinExchange(const BitcoinExchange& src) : _data(src._data) {}
BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& rhs) {
    if (this != &rhs) _data = rhs._data;
    return *this;
}
BitcoinExchange::~BitcoinExchange() {}

void BitcoinExchange::loadDatabase(const std::string& filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open()) throw std::runtime_error("Error: could not open database.");

    std::string line, date;
    float rate;
    std::getline(file, line); // ヘッダーを飛ばす
    while (std::getline(file, line)) {
        size_t comma = line.find(',');
        if (comma != std::string::npos) {
            date = line.substr(0, comma);
            rate = std::atof(line.substr(comma + 1).c_str());
            _data[date] = rate;
        }
    }
}

bool BitcoinExchange::isValidDate(const std::string& date) const {
    if (date.length() != 10 || date[4] != '-' || date[7] != '-') return false;
    int y = std::atoi(date.substr(0, 4).c_str());
    int m = std::atoi(date.substr(5, 2).c_str());
    int d = std::atoi(date.substr(8, 2).c_str());
    if (m < 1 || m > 12 || d < 1 || d > 31) return false;
    return true;
}

void BitcoinExchange::processInput(const std::string& filename) {
    std::ifstream file(filename.c_str());
    if (!file.is_open()) {
        std::cerr << "Error: could not open file." << std::endl;
        return;
    }

    std::string line;
    std::getline(file, line); // ヘッダー
    while (std::getline(file, line)) {
        size_t sep = line.find('|');
        if (sep == std::string::npos) {
            std::cerr << "Error: bad input => " << line << std::endl;
            continue;
        }
        std::string date = line.substr(0, sep - 1);
        // 空白をトリミング
        date.erase(std::remove(date.begin(), date.end(), ' '), date.end());
        
        if (!isValidDate(date)) {
            std::cerr << "Error: bad input => " << date << std::endl;
            continue;
        }

        float val = std::atof(line.substr(sep + 1).c_str());
        if (val < 0) {
            std::cerr << "Error: not a positive number." << std::endl;
        } else if (val > 1000) {
            std::cerr << "Error: too large a number." << std::endl;
        } else {
            // 最も近い過去の日付を検索
            std::map<std::string, float>::iterator it = _data.upper_bound(date);
            if (it != _data.begin()) {
                --it;
                std::cout << date << " => " << val << " = " << (val * it->second) << std::endl;
            } else {
                std::cerr << "Error: no data for this date." << std::endl;
            }
        }
    }
}