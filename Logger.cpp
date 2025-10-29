#include "Logger.h"

Logger::Logger(){

}

Logger::~Logger(){

}

void Logger::Log(const char *fileName, char *text){
	ofstream outputStream(fileName, ios::out | ios::app);

	if ( !outputStream){
		cout <<"ERROR at creating file " << fileName <<endl;
		return;
	}
	outputStream << text ;
}