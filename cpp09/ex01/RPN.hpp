#ifndef RPN_HPP
#define RPN_HPP
#include <iostream>
#include <stack>
#include <sstream>
#include <stdexcept>
#include <cctype>
#include <climits>
class RPN
{
private:
	void performOperation(std::stack<long> &stack, char c);
public:
	RPN();
	~RPN();
	RPN(const RPN &other);
	RPN &operator=(const RPN &other);
	long Process(const std::string &str);
};

#endif
