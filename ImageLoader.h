#include <stdio.h>
#include <stdlib.h>
#include <GL\glaux.h>
#include <GL\glut.h>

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

extern GLuint texture[3];

int LoadGLTextures(char *fileName){
	int STATUS = FALSE;
	AUX_RGBImageRec *textureImage[1];

	memset(textureImage, 0, sizeof( AUX_RGBImageRec *) * 1);

	
	//Load the texture images
	if ( textureImage[0] = LoadBMP(fileName))
	{
		STATUS = TRUE;
		//1. generate textures
		glGenTextures(3, texture);

		//2. Bind the texture[0] to GL_NEAREST
		glBindTexture(GL_TEXTURE_2D, texture[0]);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexImage2D(GL_TEXTURE_2D, 0, 3, textureImage[0]->sizeX, textureImage[0]->sizeY, 0, GL_RGB, GL_UNSIGNED_BYTE, textureImage[0]->data);

		//3. Bind the texture[1] to GL_LINEAR_FILTERED
		glBindTexture(GL_TEXTURE_2D, texture[1]);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexImage2D(GL_TEXTURE_2D, 0, 3, textureImage[0]->sizeX, textureImage[0]->sizeY, 0, GL_RGB, GL_UNSIGNED_BYTE, textureImage[0]->data);

		//4. Bind the texture[1] to GL_LINEAR_FILTERED
		glBindTexture(GL_TEXTURE_2D, texture[2]);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_NEAREST);
		glTexImage2D(GL_TEXTURE_2D, 0, 3, textureImage[0]->sizeX, textureImage[0]->sizeY, 0, GL_RGB, GL_UNSIGNED_BYTE, textureImage[0]->data);
	}

	if ( textureImage[0]){
		if ( textureImage[0]->data){
			free(textureImage[0]->data);
		}
		free(textureImage[0]);
	}
	return STATUS;
}

int Load3GLTextures(char*fileName1, char *fileName2, char *fileName3){
	
	
	int STATUS = FALSE;
	AUX_RGBImageRec *textureImage[1];

	memset(textureImage, 0, sizeof( AUX_RGBImageRec *) * 1);

	glGenTextures(3, texture); //generate three textures

	//Load first texture image
	if ( textureImage[0] = LoadBMP(fileName1))
	{
		STATUS = TRUE;
		//2. Bind the texture[0] to GL_NEAREST
		glBindTexture(GL_TEXTURE_2D, texture[0]);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexImage2D(GL_TEXTURE_2D, 0, 3, textureImage[0]->sizeX, textureImage[0]->sizeY, 0, GL_RGB, GL_UNSIGNED_BYTE, textureImage[0]->data);
	}
	else
	{
		return FALSE;
	}
	//Load second texture image
	memset(textureImage, 0, sizeof( AUX_RGBImageRec *) * 1);
	if ( textureImage[0] = LoadBMP(fileName2))
	{
		STATUS = TRUE;
		//2. Bind the texture[0] to GL_NEAREST
		glBindTexture(GL_TEXTURE_2D, texture[1]);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexImage2D(GL_TEXTURE_2D, 0, 3, textureImage[0]->sizeX, textureImage[0]->sizeY, 0, GL_RGB, GL_UNSIGNED_BYTE, textureImage[0]->data);
	}
	else{
		return FALSE;
	}

	memset(textureImage, 0, sizeof( AUX_RGBImageRec *) * 1);
	//Load third texture image
	if ( textureImage[0] = LoadBMP(fileName3))
	{
		STATUS = TRUE;
		//2. Bind the texture[0] to GL_NEAREST
		glBindTexture(GL_TEXTURE_2D, texture[2]);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexImage2D(GL_TEXTURE_2D, 0, 3, textureImage[0]->sizeX, textureImage[0]->sizeY, 0, GL_RGB, GL_UNSIGNED_BYTE, textureImage[0]->data);
	}
	else{
		return FALSE;
	}
	return STATUS;
}
