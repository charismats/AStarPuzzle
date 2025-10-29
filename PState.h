#ifndef PUZZLE_STATE_H

#define PUZZLE_STATE_H
#include <iostream>
#include <fstream>
#include "Logger.h"

using namespace std;

//#define TYPE1	//define initial state of type 1
#define TYPE2	//define initial state of type 2
//#define TYPE3   //define initial state of type 3

#ifndef FILEOUTPUTLOG

#define HEURISTIC1		//Calculate the wrong position

#ifndef HEURISTIC1
#define HEURISTIC2		//Calculate the correct position
#endif

#ifdef TYPE1
#define FILEOUTPUTLOG "Log1.txt"
#endif
#ifdef TYPE2
#define FILEOUTPUTLOG "Log2.txt"
#endif
#ifdef TYPE3
#define FILEOUTPUTLOG "Log3.txt"
#endif

#endif

const int BOARD_W = 5;
const int BOARD_H = 5;

extern int g_GoalState[BOARD_W][BOARD_H];

class PState{
public:

	PState(const PState *other){
		m_CurrentState = new int *[BOARD_W];
		for(int i = 0 ; i < BOARD_H; i++)
			m_CurrentState[i] = new int[BOARD_H];

		for(int i = 0 ; i < BOARD_W; i++){
			for(int j = 0 ; j < BOARD_H; j++){
				m_CurrentState[i][j] = other->m_CurrentState[i][j];
			}
		}
		G = 1;
		H = 0;
	}
	PState(bool isInitial){
		m_CurrentState = new int *[BOARD_W];
		for(int i = 0 ; i < BOARD_H; i++)
			m_CurrentState[i] = new int[BOARD_H];
		//memset(m_CurrentState, 0, sizeof(int) * BOARD_W * BOARD_H);

		if ( isInitial)
		{
#ifdef TYPE1
			ifstream stream("InitialState1.txt", ios::in);
			if ( !stream){
				cout << "Cannot open file " << endl;
				exit(1);
			}
			for ( int i = 0 ; i < BOARD_W; i++)
				for ( int j = 0 ; j < BOARD_H ; j++)
				{
					int x; 
					stream >> x;
					m_CurrentState[i][j] = x;
				}
#endif
#ifdef TYPE2
				ifstream stream("InitialState2.txt", ios::in);
				if ( !stream){
					cout << "Cannot open file " << endl;
					exit(1);
				}
				for ( int i = 0 ; i < BOARD_W; i++)
					for ( int j = 0 ; j < BOARD_H ; j++)
					{
						int x; 
						stream >> x;
						m_CurrentState[i][j] = x;
					}
#endif
#ifdef TYPE3
					ifstream stream("InitialState3.txt", ios::in);
					if ( !stream){
						cout << "Cannot open file " << endl;
						exit(1);
					}
					for ( int i = 0 ; i < BOARD_W; i++)
						for ( int j = 0 ; j < BOARD_H ; j++)
						{
							int x; 
							stream >> x;
							m_CurrentState[i][j] = x;
						}
#endif
		}

		G = 1;
		parent = 0;
	}
	~PState(){
		for(int i = 0 ; i < BOARD_W; i++)
			delete [] m_CurrentState[i];
		delete [] m_CurrentState;
	}

	bool operator== (const PState &right) const {
		//cout << "Operator overloading equality called" <<endl;
		for ( int i = 0 ; i < BOARD_W; i++)
			for ( int j = 0 ; j < BOARD_H; j++)
				if ( m_CurrentState[i][j] != right.m_CurrentState[i][j])
					return false;
		return true;
	}

	void PrintState(){
		char text[40];
		for ( int i = 0 ; i < BOARD_W; i++){
			for ( int j = 0 ; j < BOARD_H; j++){
				char buff[20];
				cout << m_CurrentState[i][j] << " ";
#ifdef FILEOUTPUTLOG
				sprintf(buff, "%d ", m_CurrentState[i][j]);
				Logger::Log(FILEOUTPUTLOG, buff);
#endif
			}
			cout << endl;
#ifdef FILEOUTPUTLOG
			Logger::Log(FILEOUTPUTLOG, "\n");
#endif
		}
		cout << "F = " << getF() << " G = " <<getG() << " H = "<< getH() << endl <<endl;
#ifdef FILEOUTPUTLOG
		sprintf(text, "F = %d G = %d H = %d \n\n", getF(), getG(), getH());
		Logger::Log(FILEOUTPUTLOG,text);
#endif
	}

	bool CheckLegalMovement(int emptyX, int emptyY){
		if ( emptyX < 0 || emptyX >= BOARD_H)
			return false;
		if ( emptyY < 0 || emptyY >= BOARD_W)
			return false;

		return true;
	}

	void GetEmptyPosition(int &emptyX, int &emptyY){
		for(int i = 0 ; i < BOARD_W; i++){
			for(int j = 0 ; j < BOARD_H; j++){
				if( m_CurrentState[i][j] == 0 ){
					emptyX = i; emptyY = j;
					return;
				}
			}
		}
	}

	bool IsGoalState(){
		for( int i = 0 ; i < BOARD_W; i++)
			for ( int j = 0 ; j < BOARD_H; j++)
				if ( m_CurrentState[i][j] != g_GoalState[i][j] )
					return false;
		return true;
	}
	void ComputeHeuristic(){
		//calculate Heuristic based on the wrong position 
		H = 0;
		for( int i = 0 ; i < BOARD_W; i++)
			for ( int j = 0 ; j < BOARD_H; j++)
#ifdef HEURISTIC1
				if ( m_CurrentState[i][j] != g_GoalState[i][j] )
#else
				if (  m_CurrentState[i][j] == g_GoalState[i][j] )
#endif
					H++;

		F = G + H;
	}

	int **m_CurrentState;

	//Accessor
	int getF(){
		return F = G + H;
	}
	int getG(){
		return G;
	}
	int getH(){
		return H;
	}
	void setF(int v){
		F = v;
	}
	void setG(int v){
		G = v;
	}
	void setH(int v){
		H = v;
	}
	PState *parent;
private:
	int F;
	int G; //always one 
	int H;
};
#endif