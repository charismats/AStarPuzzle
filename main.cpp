#include "CellNode.h"
#include "BHeap.h"
#include "OGL.h"
#include <queue>
using namespace std;
#pragma region UNUSED_CODE
struct ptr_less{
	template<class T>
	bool operator()(const T &left, const T &right) const{
		return ( (left) < (right));
	}
};
struct ptr_greater{
	template<class T>
	bool operator()(const T &left, const T &right) const{
		return ( (left) > (right));
	}
};
/*
//Overload the < operator
bool operator< (const CellNode &n1, const CellNode &n2){
	return n1.getF() < n2.getF();
}

//Overload the > operator
bool operator> (const CellNode &n1, const CellNode &n2){
	return n1.getF() > n2.getF();
}
*/
#pragma endregion

const int TIMER = 2000;

OGL *ogl;		//OGL manager object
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

int main(int argc, char *argv[])
{
	
	int heuristic;

#pragma region UNUSEDCODE
	/*printf("Heuristic function selection:\n\n");
	printf("1. Manhattan heuristic\n");
	printf("2. Euclidean heuristic\n");
	printf("3. Diagonal heuristic\n");
	scanf("%d",&heuristic);
	
	if ( heuristic == 1)
	{
		printf("Manhattan Distance heuristic is selected\n");	
#ifndef MANHATTAN
	#define MANHATTAN
#endif 
	}
	else if ( heuristic == 2){
		printf("Euclidean Squared Distance heuristic is selected\n");
#ifndef EUCLIDEAN
	#define EUCLIDEAN
#endif 
	}
	else {
		printf("Diagonal Distance heuristic is selected\n");
#ifndef DIAGONAL
	#define DIAGONAL
#endif 
	}*/
#pragma endregion

	int map;
	printf("\n\nMap selection meenu:\n\n");
	printf("0. No default map\n");
	printf("1. Default map 1\n");
	printf("2. Default map 2\n");
	printf("3. Maze map\n");
	scanf("%d",&map);
	printf("Map %d is selected\n",map);

	printf("*******BEGIN THE A STAR APPLICATION*******\n");
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
	glutInitWindowSize(WIDTH, HEIGHT);
	glutInitWindowPosition( WIDTH, 0);
	glutCreateWindow("A Star - Pathfinding Example");

	//Create the rendering system
	ogl = new OGL(map);
	ogl->InitializeGL();

	glutReshapeFunc(Reshape);
	glutDisplayFunc(Render);
	glutIdleFunc(Render);
	glutKeyboardFunc(Keyboard);
	glutPassiveMotionFunc(Mouse);
	glutMouseFunc(MouseClick);
	glutTimerFunc(TIMER,Timer,0);
	glutMainLoop();
	
	if ( ogl){
		ogl = NULL;
		delete ogl;
	}
	
	return 0;
}