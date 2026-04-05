#include "mdb.h"
#include <cstdio>
#include <cstring>
#include <utility>

std::ostream& operator<<(std::ostream& output, const MdbRec& rec) {
	output << '{' << rec.name << "} said {" << rec.msg << '}';
	return output;
}

MdbReader::MdbReader(const char *fn) : fp(nullptr) {
	fp = std::fopen(fn, "rb");
	if (!fp) {
		die("fopen");
	}

	MdbRec recording;
	while (std::fread(&recording, sizeof(MdbRec), 1, fp) == 1) {
		list.push_back(recording);
	}

	if (std::ferror(fp)) {
		die("fread");
	}
}

MdbReader::MdbReader(MdbReader&& other) : fp(other.fp), list(std::move(other.list)) {
	other.fp = nullptr;
}

MdbReader::~MdbReader() {
	if (fp) {
		std::fclose(fp);
		fp = nullptr;
	}
}

MdbWriter::MdbWriter(const char *fn, bool overwrite) : fp(nullptr){
	fp = std::fopen(fn, overwrite ? "wb" : "ab");

	if (!fp) {
		die("fopen");
	}
}

MdbWriter::MdbWriter(MdbWriter&& other) : fp(other.fp) {
	other.fp = nullptr;
}

MdbWriter::~MdbWriter() {
	if (fp) {
		std::fclose(fp);
		fp = nullptr;
	}
}

MdbWriter& MdbWriter::operator<<(const MdbRec& recording) {
	if (std::fwrite(&recording, sizeof(MdbRec), 1, fp) != 1) {
		die("fwrite");
	}

	if (std::fflush(fp) != 0) {
		die("fflush");
	}

	return *this;
}

Mdb::Mdb(const char *fn) : MdbWriter(fn, false), MdbReader(fn) {

}

Mdb& Mdb::operator<<(const MdbRec& rec) {
	MdbWriter::operator<<(rec);
	list.push_back(rec);
	return *this;
}
