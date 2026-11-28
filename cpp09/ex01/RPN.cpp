#include "RPN.hpp"

RPN::RPN() {}

RPN::~RPN() {}

RPN::RPN(const RPN &other) {
	(void)other;
}

RPN &RPN::operator=(const RPN &other)
{
	(void)other;
	return *this;
}

long RPN::Process(const std::string &str)
{
	std::stack<long> stack;
	std::istringstream iss(str);
	std::string tmp;
	std::string operators = "+-*/";
	while (iss >> tmp)
	{
		if (tmp.length() == 1 && std::isdigit(tmp[0]))
			stack.push((tmp[0] - '0'));
		else if (tmp.length() == 1 && operators.find(tmp[0]) != std::string::npos)
			performOperation(stack, tmp[0]);
		else
			throw std::invalid_argument("Error: Invalid token in expression");
	}
	if (stack.size() != 1)
		throw std::runtime_error("Error: input has too many values");
	return stack.top();
}

static bool overflows(long a, long b, char op)
{
	switch (op)
	{
	case '+':
		return (b > 0 && a > LONG_MAX - b) || (b < 0 && a < LONG_MIN - b);
	case '-':
		return (b < 0 && a > LONG_MAX + b) || (b > 0 && a < LONG_MIN + b);
	case '*':
		if (a == 0 || b == 0)
			return false;
		if (a > 0 && b > 0)
			return a > LONG_MAX / b;
		if (a > 0 && b < 0)
			return b < LONG_MIN / a;
		if (a < 0 && b > 0)
			return a < LONG_MIN / b;
		return b < LONG_MAX / a;
	}
	return false;
}

void RPN::performOperation(std::stack<long> &stack, char c)
{
	if (stack.size() < 2)
		throw std::runtime_error("Error: Insufficient values in expression.");
	long b = stack.top();
	stack.pop();
	long a = stack.top();
	stack.pop();
	if (overflows(a, b, c))
		throw std::runtime_error("Error: result out of range");
	switch (c)
	{
	case '+':
		stack.push(a + b);
		break;
	case '-':
		stack.push(a - b);
		break;
	case '*':
		stack.push(a * b);
		break;
	case '/':
		if (b == 0)
			throw std::runtime_error("Error: undefined division");
		if (a == LONG_MIN && b == -1)
			throw std::runtime_error("Error: result out of range");
		stack.push(a / b);
		break;
	default:
		throw std::runtime_error("Error: Unknown operator");
	}
}
