#ifndef A_STAR_H
#define A_STAR_H
#include <vector>

#include "Vector3.h"
#include "PState.h"
#include "Logger.h"

#define _DEBUG
#define MAXITERATION 100	//Control how many iteration of A Star can be run
#define GREEDY		//configure whether to use A* or normal Greedy search

#define WIDTH  480
#define HEIGHT 480
#define TILESIZE 160

const int ROW = (int)WIDTH/TILESIZE;		//3
const int COL = (int)HEIGHT/TILESIZE;		//3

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
	std::vector<PState *> m_openList;
	std::vector<PState *> m_closedList;
	std::vector<PState *> m_pathToGoal; //store position of empty tile space

	PState *m_start;
	PState *m_goal;
	bool m_walls[ROW][COL];

	PState *BuildNextSuccessor(PState *current, int emptyX, int emptyY, int moveTo);
	void SetStartAndGoal(PState *start, PState *goal);
	void PathOpened(int x, int z, float newCost, PState *parent);
	PState *GetNextState();
	
	//The grid
	//COLOR gridColor[WORLDSIZE][WORLDSIZE];
};
#endif