#ifndef PRACTICE_1_ERRORS_H
#define PRACTICE_1_ERRORS_H
#include <stdexcept>
#include <string>
using namespace std;
class FileError : public runtime_error {
public:
    FileError(const string& msg) : runtime_error("File error: " + msg) {}
};

class FormatError : public runtime_error {
public:
    FormatError(const string& msg) : runtime_error("Wrong data: " + msg) {}
};
class ArgumentError : public runtime_error {
public:
    ArgumentError(const string& msg) : runtime_error("Invalid argument: " + msg) {}
};


#endif //PRACTICE_1_ERRORS_H