#include "mdb.h"
#include <cstdio>
#include <cstring>

std::ostream& operator<<(std::ostream& os, const MdbRec& rec) {
	return os << '{' << rec.name << "} said {" << rec.msg << '}';
}

Mdb::Mdb(const char *fn) : fp(nullptr) {
	fp = std::fopen(fn,"a+b");

	if (!fp) {
		die("fopen");
	}

	if (std::fseek(fp, 0, SEEK_SET) != 0) {
		die("fseek");
	}

	MdbRec recording;
	while (std::fread(&recording, sizeof(MdbRec), 1, fp) == 1) {
		list.push_back(recording);
	}

	if (std::ferror(fp)) {
		die("fread");
	}
}

Mdb::~Mdb() {
	if (fp) {
		std::fclose(fp);
		fp = nullptr;
	}
}

Mdb& Mdb::operator<<(const MdbRec& recording) {
	if (std::fwrite(&recording, sizeof(MdbRec), 1, fp) != 1) {
		die("fwrite");
	}

	if (std::fflush(fp) != 0) {
		die("fflush");
	}

	list.push_back(recording);
	return *this;
}

