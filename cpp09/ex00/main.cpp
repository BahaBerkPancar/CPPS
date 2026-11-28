#include "BitcoinExchange.hpp"

int main(int argc, char** argv) {
	if (argc != 2)
		return (std::cerr << "Error: usage: " << argv[0] << " <input_file>" << std::endl, 1);

	try {
		std::string executable(argv[0]);
		std::string::size_type slash = executable.find_last_of('/');
		std::string fallback;
		if (slash != std::string::npos)
			fallback = executable.substr(0, slash + 1) + "data.csv";
		BitcoinExchange btcExchange("data.csv", fallback);
		btcExchange.processInputFile(argv[1]);
	} catch (const std::exception& e) {
		std::cerr << "Error: " << e.what() << std::endl;
		return 1;
	}
	return 0;
}
