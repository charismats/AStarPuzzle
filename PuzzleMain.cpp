//#include "AStar.h"
#include "OGL.h"
#define TIMER 100
#ifndef USEOPENGL
#define USEOPENGL
#endif
int g_GoalState[BOARD_W][BOARD_H] = {
		{ 1, 2, 3, 4, 5},
		{ 6, 7, 8, 9,10},
		{11,12,13,14,15},
		{16,17,18,19,20},
		{21,22,23,24, 0}
	};

OGL *ogl;			//pointer to ogl renderer system
AStar *astar;		//pointer to astar engine system

void InitGL(){
	ogl->InitializeGL();
}
void Render(){
	ogl->RenderGL();
}
void Reshape(int w, int h){
	ogl->Reshape(w,h);
}
void Keyboard(unsigned char key, int x, int y){
	ogl->KeyBoard(key, x, y);
}
void Mouse(int x, int y){
	ogl->Mouse(x,y);
}
void MouseClick(int button, int state, int x, int y){
	ogl->MouseClick(button, state, x, y);
}

void Timer(int id){
	ogl->Timer(id);
	glutPostRedisplay();
	glutTimerFunc(TIMER,Timer,0);
}


void RunOpenGLVisual(int &argc, char *argv[]){
	ogl = new OGL(astar, astar->getPathToGoal());

	glutInit(&argc, argv);

	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
	glutInitWindowSize(WIDTH,HEIGHT);
	glutInitWindowPosition(WIDTH, 0);
	glutCreateWindow("A Star 24 Puzzle Example");

	glutReshapeFunc(Reshape);
	glutDisplayFunc(Render);
	glutIdleFunc(Render);
	glutKeyboardFunc(Keyboard);
	glutPassiveMotionFunc(Mouse);
	glutMouseFunc(MouseClick);
	glutTimerFunc(TIMER,Timer,0);

	glutMainLoop();
	return;
}

int main( int argc, char *argv[]){
	astar = new AStar;

	PState *initial = new PState(true);
	PState *goal = new PState(false);
	for (int i = 0 ; i < BOARD_W; i++)
		for(int j = 0 ; j < BOARD_H; j++)
			goal->m_CurrentState[i][j] = g_GoalState[i][j];

	astar->FindSolution(initial, goal);

	//Run AStar
	while ( astar->m_foundGoal == false && astar->getOpenListSize() >0){
		if ( astar->iteration > MAXITERATION)
			break;
		astar->ContinueFind();
	}

	if ( astar->m_foundGoal){
		char buf[200];
		//YAY found the goal
		printf("A Star found the goal state and solution\nNumber of ITERATION = %d\n>> THE SOLUTION IS : <<\n\n",astar->iteration);	
		sprintf(buf, "A Star found the goal state and solution\nNumber of ITERATION = %d\n>> THE SOLUTION IS : <<\n\n",astar->iteration);

#ifdef FILEOUTPUTLOG
		Logger::Log(FILEOUTPUTLOG, buf);
#endif
		std::vector<PState *> pathToGoal = astar->getPathToGoal();
		size_t lengthPath = pathToGoal.size();
		for(unsigned int i = 0 ; i < lengthPath; i++){
			pathToGoal[lengthPath - 1 - i]->PrintState();
		}
#ifdef USEOPENGL
		RunOpenGLVisual(argc, argv);
#endif
	}
	else if ( astar->getOpenListSize() < 0 || !astar->m_foundGoal){
		printf("A Star cannot find solution\n");
#ifdef FILEOUTPUTLOG
		Logger::Log(FILEOUTPUTLOG, "A Star cannot find the solution\n");
#endif
	}
	delete astar;
	delete initial;
	delete goal;
	delete ogl;
}