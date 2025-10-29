#ifndef OGL_H
#define OGL_H

#include "AStar.h"
#include <stdio.h>
#include <stdlib.h>
#include <GL\glut.h>
#include <GL\glaux.h>
//#define USETEXTURE2D --DON'T USE TEXTURE

class OGL{
public:
	OGL( AStar *, std::vector<PState *> sol);
	~OGL();
	//OGL related 
	void InitializeGL();
	void RenderGL();
	void DrawNum(int x, int y, const char text[2]);
	void Reshape(int w, int h);
	void Timer(int id);

	//User input handlers
	void KeyBoard(unsigned char key, int x, int y);
	void Mouse(int x, int y);
	void MouseClick(int button, int state, int x, int y);
	void ResetGrid();

private:
	GLfloat aspectRatio;

	std::vector<PState *> solution;
	AStar *astar;				//pointer to the AStar class
	bool startSet;				//boolean to indicate if start state is set
	bool goalSet;				//boolean to indicate if goal state is set
	
	GLuint textures[8];			//load 8 different textures
	int LoadGLTextures();
	AUX_RGBImageRec *LoadBMP(char *fileName){
		FILE *file = NULL;
		if ( !fileName ){
			return NULL;
		}

		fopen_s(&file,fileName,"r");

		if ( file ){
			fclose(file);
			AUX_RGBImageRec *ret = auxDIBImageLoad(fileName);
			return ret;
		}
		return NULL;
	}

	short currentPosPath;
};
#endif