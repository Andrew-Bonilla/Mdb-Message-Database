/*
 * mdb-add-multi.cpp
 */

#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <cstring>
#include <cctype>

#include "mdb.h"

/*
 * DO NOT MODIFY this file.
 */

static void sanitize(char* s)
{
    while (*s) {
        if (!isprint(*s))
            *s = ' ';
        s++;
    }
}

int main(int argc, char** argv)
{
    try {
        /*
         * open the database files specified by stdin
         */

        std::vector<Mdb> mdbs;
        std::string line;

        for (;;) {
            std::cout << "database filename please (leave empty when done): " << std::flush;
            if (std::getline(std::cin, line).eof())
                throw std::runtime_error("could not read filename");
            else if (!std::cin.good())
                die("std::getline");
            if (line.empty())
                break;
            mdbs.push_back(Mdb(line.c_str()));
        }

        /*
         * read name
         */

        struct MdbRec r;

        std::cout << "name please (will truncate to " << sizeof(r.name)-1 << " chars): " << std::flush;
        if (std::getline(std::cin, line).eof())
            throw std::runtime_error("could not read name");
        else if (!std::cin.good())
            die("std::getline");
        // must null-terminate the string manually after strncpy().
        std::strncpy(r.name, line.c_str(), sizeof(r.name) - 1);
        r.name[sizeof(r.name) - 1] = '\0';

        /*
         * read msg
         */

        std::cout << "msg please (will truncate to " << sizeof(r.msg)-1 << " chars): " << std::flush;
        if (std::getline(std::cin, line).eof())
            throw std::runtime_error("could not read msg");
        else if (!std::cin.good())
            die("std::getline");
        // must null-terminate the string manually after strncpy().
        std::strncpy(r.msg, line.c_str(), sizeof(r.msg) - 1);
        r.msg[sizeof(r.msg) - 1] = '\0';

        // remove non-printable chars from the strings
        sanitize(r.name);
        sanitize(r.msg);

        for (Mdb& mdb : mdbs) {

            /*
             * add the record to Mdb object and print confirmation
             */

            std::cout << std::setw(4) << (mdb << r).size() << ": " << r << std::endl;

        }
    }
    catch (const std::exception& e) {
        std::cerr << "mdb-add-multi: " << e.what() << std::endl;
        return 1;
    }

    return 0;
}
