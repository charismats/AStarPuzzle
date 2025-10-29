#ifndef LOGGER_H
#define LOGGER_H
#include <cstdio>
#include <iostream>
#include <cstdlib>
#include <fstream>
#include <time.h>

using namespace std;

class Logger{
public:
	Logger();
	~Logger();

	static void Log(const char *fileName, char *text);
};
#endif