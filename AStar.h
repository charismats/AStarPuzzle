#ifndef A_STAR_H
#define A_STAR_H
#include <vector>

#include "Vector3.h"
#include "PState.h"
#include "Logger.h"


#define _DEBUG
#define MAXITERATION 100	//Control how many iteration of A Star can be run
//#define GREEDY		//configure whether to use A* or normal Greedy search

#define WIDTH  640
#define HEIGHT 640
#define TILESIZE 160

const int ROW = (int)WIDTH/TILESIZE;		//4
const int COL = (int)HEIGHT/TILESIZE;		//4

class AStar{
public:
	AStar(void);
	~AStar(void);

	//USE these functions
	void FindSolution(PState *initial, PState *goal);
	void ContinueFind();

	void ClearOpenList(){
		m_openList.clear();
	}
	void ClearClosedList(){
		m_closedList.clear();
	}
	void ClearPathToGoal(){
		m_pathToGoal.clear();
	}
	bool m_initializedStartGoal;
	bool m_foundGoal;

	std::vector<PState *> getPathToGoal(){
		return m_pathToGoal;
	}
	size_t getOpenListSize(){
		return m_openList.size();
	}
	
	Vector3 NextPathPos( Vector3 );
	void ResetAStar();
	int iteration; //to control maximum iteration that AStar can run
private:
	std::vector<PState *> m_openList;		//OPEN list
	std::vector<PState *> m_closedList;		//CLOSED list
	std::vector<PState *> m_pathToGoal;		//PATH list

	PState *m_start;						//Initial State
	PState *m_goal;							//Goal State
	bool m_walls[ROW][COL];

	//Create next SUCC of State for Search Tree
	PState *BuildNextSuccessor(PState *current, int emptyX, int emptyY, int moveTo);	
	//Set the Start and Goal State
	void SetStartAndGoal(PState *start, PState *goal);
	
	//void PathOpened(int x, int z, float newCost, PState *parent);
	//Return the next BEST state from OPEN list
	PState *GetNextState();

};
#endif