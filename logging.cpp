#include <fstream>
#include <iostream>
#include <string>

using namespace std;

class Logger {
public:
    virtual void log(string msg) = 0;
};

class Filelogger : public Logger {
private:
    string path;

public:
    Filelogger(string givenpath) {
        path = givenpath;
    }

    void log(string msg) override {
        ofstream file(path, ios::app);
        file << msg << '\n';
    }
};

class Terminallogger : public Logger {
public:
    void log(string msg) override {
        cout << msg << '\n';
    }
};

void writeLog(Logger& logger, string msg) {
    logger.log(msg);
}

int main() {
    Terminallogger terminalLogger;
    Filelogger fileLogger("parking.log");

    writeLog(terminalLogger, "Parking lot opened");
    writeLog(fileLogger, "Parking lot opened");
    writeLog(fileLogger, "Car parked");
}