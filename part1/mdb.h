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

class Mdb {
public:

	Mdb(const char *fn);

	Mdb(const Mdb&) = delete; // copy constructor
	Mdb& operator = (const Mdb&) = delete; // copy assignment
	
	~Mdb(); // destrcutor
	
	Mdb& operator<<(const MdbRec& recording);
	
	size_t size() const {return list.size();}

	const MdbRec& operator[](size_t i) const {return list[i];}

private:
    FILE* fp;
    std::vector<MdbRec> list;
};

#endif /* _MDB_H_ */
