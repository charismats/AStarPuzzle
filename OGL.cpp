#include "OGL.h"

OGL::OGL(AStar*as, std::vector<PState *> sol){
	this->astar = as;
	solution = sol;
	currentPosPath = 0;
}
OGL::~OGL(){
	delete astar;
}

void OGL::InitializeGL(){
#ifdef USETEXTURE2D
	if ( !LoadGLTextures()){
		printf("Cannot load textures of 8 puzzle states\n");
		exit(1);
	}
	glEnable(GL_TEXTURE_2D);
	glShadeModel(GL_SMOOTH);
#endif
	glClearColor(0.0f,0.0f,0.0f,1.0f);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(0,WIDTH,HEIGHT,0,0,1);

}

int OGL::LoadGLTextures(){
	int STATUS = FALSE;
	AUX_RGBImageRec *textureImage[1];
	char fileName[20];
	memset(textureImage, 0, sizeof( AUX_RGBImageRec *) * 1);

	glGenTextures(8, textures);
	for(int i = 1; i <= 8; i++){
		sprintf(fileName,"Piece0%d.bmp",i);
		if ( textureImage[0] = LoadBMP(fileName)){
			glBindTexture(GL_TEXTURE_2D, textures[i-1]);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
			glTexImage2D(GL_TEXTURE_2D, 0, 3, textureImage[0]->sizeX, textureImage[0]->sizeY, 0, GL_RGB, GL_UNSIGNED_BYTE, textureImage[0]->data);
		}
	}
	if ( textureImage[0]){
		if ( textureImage[0]->data){
			free(textureImage[0]->data);
		}
		free(textureImage[0]);
	}
	STATUS = TRUE;
	return STATUS;
}
void OGL::RenderGL(){
	glClearColor(0.0f, 0.0f, 0.0f,1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	//glLoadIdentity();

	//draw the puzzle pieces
	PState *showState = solution[solution.size() - 1 - currentPosPath];
	int **boardState = showState->m_CurrentState;
	
	//draw the number on that pieces
	for(int i = 0 ; i < BOARD_H; i++){
		for ( int j = 0 ; j < BOARD_W ; j++){
			if ( boardState[i][j] != 0){
				char buf[2]; char logTexts[100];
				sprintf(buf,"%d",boardState[i][j]);
				switch( boardState[i][j]){
				case 1:
					glColor3f(1.0f,0.0f,0.0f);	//RED
					break;		
				case 2:
					glColor3f(0.5f,0.0f,0.0f);	//DARK RED
					break;
				case 3:
					glColor3f(0.0f,1.0f,0.0f);	//GREEN
					break;	
				case 4:
					glColor3f(0.0f,0.5f,0.0f);  //DARK GREEN
					break;
				case 5:
					glColor3f(0.0f,0.0f,1.0f);	//GREEN
					break;
				case 6:
					glColor3f(0.0f,0.0f,0.5f);	//DARK GREEN
					break;
				case 7:
					glColor3f(0.5f,0.0f,0.5f);	//DARK PURPLE
					break;
				case 8:
					glColor3f(0.5f,0.5f,0.5f);	//GRAY
					break;
				}
				int x1 = j * TILESIZE;
				int y1 = i * TILESIZE;
				int x2 = x1 + TILESIZE;
				int y2 = y1 + TILESIZE;
#ifdef USETEXTURE2D
				glBindTexture(GL_TEXTURE_2D,textures[boardState[i][j]-1]);
				glBegin(GL_QUADS);
					glTexCoord2f(0.0f,0.0f);glVertex2f(x1,y1);
					glTexCoord2f(1.0f,0.0f);glVertex2f(x2,y1);
					glTexCoord2f(1.0f,1.0f);glVertex2f(x2,y2);
					glTexCoord2f(0.0f,1.0f);glVertex2f(x1,y2);
				glEnd();
#else
				glBegin(GL_QUADS);
					glVertex2i(x1,y1);
					glVertex2i(x2,y1);
					glVertex2i(x2,y2);
					glVertex2i(x1,y2);
				glEnd();
				DrawNum((float)(x1+TILESIZE/2),(float)(y1+TILESIZE/2), buf);
#endif				
			}
		}
	}

	//draw grid lines
	glColor3f(0.0f,1.0f,0.0f);
	glLineWidth(2.0f);
	glBegin(GL_LINES);
	float x, y;
	for(x = TILESIZE, y =TILESIZE ; x < WIDTH && y < HEIGHT; x+=TILESIZE, y+= TILESIZE){
		//draw vertical lines
		glVertex2f(x,0);glVertex2f(x,(float)HEIGHT);
		glVertex2f(0,y);glVertex2f((float)WIDTH,y);
	}
	glEnd();

	glutSwapBuffers();
}

void OGL::DrawNum(int x, int y, const char text[2]){
	int length = strlen(text);
	glColor3f(1.0f,1.0f,1.0f);
	glRasterPos2f(x,y);
	for ( int charIdx = 0 ; charIdx < length ; charIdx++)
		glutBitmapCharacter(GLUT_BITMAP_TIMES_ROMAN_24, text[charIdx]);
}
void OGL::KeyBoard(unsigned char key, int x, int y){
	switch(key){
	case 27:		//ESC
		exit(1);
		break;
	case ' ':		//SPACE
		break;
	case'a':	
		//printf("a was pressed\n");
		currentPosPath--;
		if ( currentPosPath < 0){
			currentPosPath = solution.size()-1;
		}
		break;
	case 'd':		//LEFT KEY
		//printf("d was pressed\n");
		currentPosPath++;
		if ( currentPosPath == solution.size()){
			currentPosPath = 0;
		}
		break;
	case 13:		//ENTER
		break;
	}
}

void OGL::Mouse(int x, int y){

}

void OGL::MouseClick(int button, int state, int x, int y){

}

void OGL::Reshape(int w, int h){
	if ( h < 0)
		h = 1;
	glViewport(0, 0, w, h);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	glOrtho(0,WIDTH,HEIGHT,0,0,1);
}

void OGL::Timer(int id){

}
void OGL::ResetGrid(){

}