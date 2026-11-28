#include "BitcoinExchange.hpp"

#include <cstdlib>
#include <stdexcept>

BitcoinExchange::BitcoinExchange(const std::string& filename, const std::string& fallback) {
	loadExchangeRates(filename, fallback);
}

BitcoinExchange::BitcoinExchange(const BitcoinExchange& other) {
	exchangeRates = other.exchangeRates;
}

BitcoinExchange& BitcoinExchange::operator=(const BitcoinExchange& other) {
	if (this != &other) 
		exchangeRates = other.exchangeRates;
	return *this;
}

BitcoinExchange::~BitcoinExchange() {}

void BitcoinExchange::loadExchangeRates(const std::string& filename, const std::string& fallback) {
	std::ifstream file(filename.c_str());
	if (!file.is_open() && !fallback.empty()) {
		file.clear();
		file.open(fallback.c_str());
	}
	if (!file.is_open())
		throw std::runtime_error("could not open file.");
	std::string tmp;
	std::getline(file, tmp);
	while (std::getline(file, tmp)) {
		std::istringstream ss(tmp);
		std::string date;
		std::string rateStr;
		if (std::getline(ss, date, ',') && std::getline(ss, rateStr)) {
			double rate = std::atof(rateStr.c_str());
			exchangeRates[date] = rate;
		}
	}
	file.close();
}

bool BitcoinExchange::isLeapYear(int year) const {
    return (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0));
}

bool BitcoinExchange::Valid_date_checks(const std::string& date) const{
	if (date.length() != 10 || date[4] != '-' || date[7] != '-'
		|| date.substr(0, 4).find_first_not_of("0123456789") != std::string::npos
		|| date.substr(5, 2).find_first_not_of("0123456789") != std::string::npos
		|| date.substr(8, 2).find_first_not_of("0123456789") != std::string::npos)
		return false;
	int year = std::atoi(date.substr(0, 4).c_str());
	int month = std::atoi(date.substr(5, 2).c_str());
	int day = std::atoi(date.substr(8, 2).c_str());
	if (month < 1 || month > 12 || day < 1 || year <= 0 || year > 9999 || day > 31)
		return false;
	int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	if (month == 2 && isLeapYear(year))
		daysInMonth[1] = 29;
	if (day > daysInMonth[month - 1])
		return false;
	return true;
}

double BitcoinExchange::getExchangeRate(const std::string& date) const {
	std::map<std::string, double>::const_iterator it = exchangeRates.find(date);
	if (it != exchangeRates.end())
		return it->second;
	it = exchangeRates.lower_bound(date);
	if (it == exchangeRates.begin())
		throw std::runtime_error("No exchange rate available for date: " + date);
	--it;
	return it->second;
}

void errorMessage(const std::string& msg) {
	std::cerr << "Error: " << msg << std::endl;
}

static std::string trim(const std::string& text) {
	const char* whitespace = " \t\r\n\v\f";
	std::string::size_type first = text.find_first_not_of(whitespace);
	if (first == std::string::npos)
		return "";
	return text.substr(first, text.find_last_not_of(whitespace) - first + 1);
}

void BitcoinExchange::processInputFile(const std::string& filename) const
{
	std::ifstream file(filename.c_str());
	if (!file.is_open())
		throw std::runtime_error("could not open file.");

	std::string line;
	if (!std::getline(file, line))
		return;
	if (line == "date | value" && !std::getline(file, line))
		return;

	do {
		std::string::size_type separator = line.find('|');
		if (separator == std::string::npos) {
			errorMessage("bad input => " + trim(line));
			continue;
		}
		std::string date = trim(line.substr(0, separator));
		std::string valueStr = trim(line.substr(separator + 1));
		const char* number = valueStr.c_str();
		char* end;
		double value = std::strtod(number, &end);
		if (!Valid_date_checks(date) || end == number
			|| end != number + valueStr.size()
			|| valueStr.find_first_not_of("0123456789.-") != std::string::npos) {
			errorMessage("bad input => " + trim(line));
			continue;
		}
		if (value < 0) {
			errorMessage("not a positive number.");
			continue;
		}
		if (value > 1000) {
			errorMessage("too large a number.");
			continue;
		}
		try {
			double rate = getExchangeRate(date);
			std::cout << date << " => " << value << " = " << rate * value << std::endl;
		} catch (const std::exception& e) {
			errorMessage(e.what());
		}
	} while (std::getline(file, line));
}
