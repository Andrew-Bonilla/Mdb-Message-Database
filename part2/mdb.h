/*
 * mdb.h
 */

#ifndef _MDB_H_
#define _MDB_H_

#include <iostream>
#include <vector>
#include <system_error>

#define die(msg) \
    throw std::system_error(errno, std::generic_category(), msg)

struct MdbRec {
    char name[16];
    char  msg[24];

    MdbRec() { name[0] = msg[0] = '\0'; }
};

std::ostream& operator<<(std::ostream& output, const MdbRec& rec);

class MdbWriter {
	public:
		MdbWriter(const char *fn, bool overwrite=true);
		MdbWriter(const MdbWriter&) = delete; // copy construct
		MdbWriter(MdbWriter&& other);

		~MdbWriter();

		MdbWriter& operator=(const MdbWriter&) = delete;
		MdbWriter& operator<<(const MdbRec& recording);
	
	protected:
		FILE *fp;
};

class MdbReader {
	public: 
		MdbReader(const char *fn);
		MdbReader(const MdbReader&) = delete;
		MdbReader(MdbReader&& other);

		~MdbReader();

		MdbReader& operator=(const MdbReader&) = delete;

		size_t size() const {return list.size();}
		const MdbRec& operator[](size_t i) const {return list[i];}
	protected:
		FILE *fp;
		std::vector<MdbRec> list;
};

class Mdb : public MdbWriter, public MdbReader {
	public:
		Mdb(const char *fn);

		Mdb& operator<<(const MdbRec& recording);
};


#endif /* _MDB_H_ */
