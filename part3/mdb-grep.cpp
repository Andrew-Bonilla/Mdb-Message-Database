
#include "mdb.h"
#include <iomanip>
#include <regex>
#include <cstdlib>
#include <iostream>

int main(int argc, char** argv) {
	if (argc < 3 || argc > 4) {
		std::cerr << "Please provide the correct number of arguments." << std::endl;
		return 1;
	}

	const char *pattern = argv[1];
	const char *inputdb = argv[2];
	const char *outputdb = (argc == 4) ? argv[3] : "/dev/null";

	try {
		const MdbReader r(inputdb);
		MdbWriter w(outputdb);

		std::regex regobj(pattern);
		int count = 0;

		for (size_t i = 0; i < r.size(); i++) {
			const MdbRec& recording = r[i];

			if (std::regex_search(std::string(recording.name), regobj) || std::regex_search(std::string(recording.msg), regobj)) {
				std::cout << std::setw(4) << i+1 << ": " << recording << std::endl;
				w << recording;
				count++;
			}
		}
		return (count > 0) ? 0 : 1;

	}
	catch (const std::exception& e){
		std::cerr << "mdb-grep: " << e.what() << std::endl;
		return 1;		
	}
}
