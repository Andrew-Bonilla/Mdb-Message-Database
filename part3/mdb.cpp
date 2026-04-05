#include "mdb.h"
#include <cstring>

std::ostream& operator<<(std::ostream& output, const MdbRec& recording) {
	output << '{' << recording.name << "} said {" << recording.msg << '}';
	return output;
}

std::ofstream& operator<<(std::ofstream& output, const MdbRec& recording) {
	output.write(reinterpret_cast<const char*>(&recording), sizeof(MdbRec));
	return output;
}

std::ifstream& operator>>(std::ifstream& input, MdbRec& recording) {
	input.read(reinterpret_cast<char*>(&recording), sizeof(MdbRec));
	return input;
}

MdbReader::MdbReader(const char *fn) {
	fp.open(fn, std::ios::binary);

	if (!fp.is_open()) {
		die("fopen");
	}

	MdbRec recording;
	while (fp >> recording) {
		list.push_back(recording);
	}

	if (fp.bad()) {
		die("fread");
	}
}

MdbWriter::MdbWriter(const char *fn, bool overwrite) {
	
	if (overwrite) {
		fp.open(fn, std::ios::binary | std::ios::trunc);
	}
	else {
		fp.open(fn, std::ios::binary | std::ios::app);
	}


	if (!fp.is_open()) {
		die("fopen");
	}
}

MdbWriter& MdbWriter::operator<<(const MdbRec& recording) {
	fp << recording;
	if (!fp) {
		die("fwrite");
	}

	return *this;
}

Mdb::Mdb(const char *fn) : MdbWriter(fn, false), MdbReader(fn) {

}

Mdb& Mdb::operator<<(const MdbRec& recording) {
	MdbWriter::operator<<(recording);
	list.push_back(recording);
	return *this;
}
