#include "AStar.h"

AStar::AStar(){ //OK
	m_initializedStartGoal = false;
	m_foundGoal = false;
	iteration = 0;
}

AStar::~AStar(){ //OK
	delete m_start;
	delete m_goal;
}

void AStar::FindSolution(PState *initial, PState *goal){//OK

	if ( !m_initializedStartGoal){
		ClearOpenList();
		ClearClosedList();
		ClearPathToGoal();

		//initial->ComputeHeuristic();
		//goal->ComputeHeuristic();
		SetStartAndGoal(initial, goal);
#ifdef _DEBUG
		printf("Initial : \n");
#ifdef FILEOUTPUTLOG
		Logger::Log(FILEOUTPUTLOG, "Initial :\n");
#endif
		m_start->PrintState();
		printf("Goal : \n");
#ifdef FILEOUTPUTLOG
		Logger::Log(FILEOUTPUTLOG, "Goal :\n");
#endif
		m_goal->PrintState();
#endif
		m_initializedStartGoal = true;
	}
	else{
		ContinueFind();
	}
}

void AStar::ContinueFind(){
	//Checking the list is empty or not
	iteration++;

	printf("ITERATION  = %d\n",iteration);
	if (iteration > MAXITERATION){
		printf("iteration max reached. \n");
		return;
	}
	if ( m_openList.empty()){
#ifdef _DEBUG
		printf("OPEN list is already empty\n");
#ifdef FILEOUTPUTLOG
		Logger::Log(FILEOUTPUTLOG,"OPEN list is already empty\n");
#endif
#endif
		return ;
	}

	PState *currentState = GetNextState();

	if ( (*currentState) == (*m_goal)){
#ifdef _DEBUG
		printf("Current state is the goal state. Building the path to goal\n");
#ifdef FILEOUTPUTLOG
		Logger::Log(FILEOUTPUTLOG, "Current state is the goal state. Building the path to goal\n");
#endif
#endif
		m_goal->parent = currentState->parent;

		PState *path;
		path = currentState;
		//trace back from goal state to initial state
		while ( path != NULL){
#ifdef FILEOUTPUTLOG
			path->PrintState();
#endif
			m_pathToGoal.push_back(path);
			path = path->parent;
		}
		m_foundGoal = true;
		return;
	}
	else{
#ifdef _DEBUG
		printf("Exploring current state to get next successors\n");
#ifdef FILEOUTPUTLOG
		Logger::Log(FILEOUTPUTLOG,"Exploring current state to get next successors\n");
#endif
		currentState->PrintState();
#endif
		// if the current cell is not the goal cell
		int emptyX;
		int emptyY;
		currentState->GetEmptyPosition(emptyX, emptyY);
		bool canLeft = currentState->CheckLegalMovement(emptyX, emptyY-1);
		bool canRight = currentState->CheckLegalMovement(emptyX, emptyY+1);
		bool canUp = currentState->CheckLegalMovement(emptyX-1, emptyY);
		bool canDown = currentState->CheckLegalMovement(emptyX+1, emptyY);

		PState *succ;
		if ( canLeft){
			succ = BuildNextSuccessor(currentState, emptyX, emptyY, 0);
			if ( succ != NULL){
				succ->ComputeHeuristic();
#ifdef FILEOUTPUTLOG
				Logger::Log(FILEOUTPUTLOG, "Left Successor\n");
#endif
#ifdef _DEBUG

				succ->PrintState();
#endif
				m_openList.push_back(succ);
			}
		}
		if ( canUp){
			succ = BuildNextSuccessor(currentState, emptyX, emptyY, 1);
			if ( succ != NULL){
				succ->ComputeHeuristic();
#ifdef FILEOUTPUTLOG
				Logger::Log(FILEOUTPUTLOG, "Up Successor\n");
#endif
#ifdef _DEBUG
				succ->PrintState();
#endif
				m_openList.push_back(succ);
			}
		}
		if ( canRight){
			succ = BuildNextSuccessor(currentState, emptyX, emptyY, 2);
			if ( succ != NULL){
				succ->ComputeHeuristic();
#ifdef FILEOUTPUTLOG
				Logger::Log(FILEOUTPUTLOG, "Right Successor\n");
#endif
#ifdef _DEBUG
				succ->PrintState();
#endif
				m_openList.push_back(succ);
			}
		}
		if ( canDown){
			succ = BuildNextSuccessor(currentState, emptyX, emptyY, 3);
			if ( succ != NULL){
				succ->ComputeHeuristic();
#ifdef FILEOUTPUTLOG
				Logger::Log(FILEOUTPUTLOG, "Down Successor\n");
#endif
#ifdef _DEBUG
				succ->PrintState();
#endif
				m_openList.push_back(succ);
			}
		}

		for(unsigned int i =0; i < m_openList.size(); i++){
			if ( (*currentState) == (*m_openList[i])){
				m_openList.erase(m_openList.begin() + i);
			}
		}
	}
}

PState * AStar::GetNextState(){ //OK
	PState *nextState = NULL;
	float minF = 1000.0f;		//Set the min F value to infinity or large value
	float maxF = -1000.0f;
	int cellIndex = -1;			//set that we index of minimum value is -1
	//find the cell having minimum F cost
	for (unsigned int i = 0; i < m_openList.size(); i++){
#ifdef HEURISTIC1
		if ( m_openList[i]->getF() < minF)
		{
			minF = m_openList[i]->getF();
			cellIndex = i;
		}
#else
		if ( m_openList[i]->getF() > maxF)
		{
			maxF = m_openList[i]->getF();
			cellIndex = i;
		}
#endif

	}

	if ( cellIndex != -1 ){
		nextState = m_openList[cellIndex];
#ifdef _DEBUG
		printf("Find the least F cost of next state with H = %d\n", nextState->getF());
#endif

		m_closedList.push_back(nextState);
		m_openList.erase(m_openList.begin() + cellIndex);
	}
	return nextState;
}

void AStar::SetStartAndGoal(PState *initial, PState *goal){ //STILL ERROR HERE
	m_start = new PState( initial );
	m_start->setG(0);
	//m_start->setH(initial->getH());
	m_start->ComputeHeuristic();
	m_start->parent = NULL;

	m_goal = new PState( goal );
	m_goal->setG(0);
	m_goal->setH(0);
	m_goal->setF(0);

	m_openList.push_back(m_start);
#ifdef _DEBUG
	printf("Start Puzzle state has been added to OPEN list\n");
#ifdef FILEOUTPUTLOG
	Logger::Log(FILEOUTPUTLOG,"Start Puzzle state has been added to OPEN list\n");
#endif
	m_start->PrintState();
#endif

}

PState* AStar::BuildNextSuccessor(PState *current, int spX, int spY, int moveTo){
	//PState successor(current);
	PState *successor = new PState(current);
	successor->parent = current;			//current state is the parent of successor state
#ifndef GREEDY		// USE A Star Algorithm
	successor->setG( current->getG() + 1);	//increment the G cost
#else
	successor->setG(0);
#endif

	int swap = 0;
	switch(moveTo){
	case 0: //LEFT
		successor->m_CurrentState[spX][spY] = successor->m_CurrentState[spX][spY-1];
		successor->m_CurrentState[spX][spY-1] = swap;

		break;
	case 1: //UP
		successor->m_CurrentState[spX][spY] = successor->m_CurrentState[spX-1][spY];
		successor->m_CurrentState[spX-1][spY] = swap;
		break;
	case 2: //RIGHT
		successor->m_CurrentState[spX][spY] = successor->m_CurrentState[spX][spY+1];
		successor->m_CurrentState[spX][spY+1] = swap;
		break;
	case 3://DOWN
		successor->m_CurrentState[spX][spY] = successor->m_CurrentState[spX+1][spY];
		successor->m_CurrentState[spX+1][spY] = swap;
		break;

	}
	//check whether successor is already in CLOSED list
	for(unsigned int i = 0 ; i < m_closedList.size(); i++){
		if ( (*successor) == (*m_closedList[i])){
			printf("The current state has been explored\n");
#ifdef FILEOUTPUTLOG
			Logger::Log(FILEOUTPUTLOG, "The successor state has been explored\n");
			successor->PrintState();
#endif
			return NULL;
		}
	}
	return successor;
}