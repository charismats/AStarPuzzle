#ifndef VECTOR3_H
#define VECTOR3_H
#include <math.h>

struct Vector3{
	int x, y, z;
	float xF, yF, zF;

	//Vector3();
	//Vector3(int x, int y, int z) : x(x), y(y), z(z){

	//}
	//Subtract vector
	Vector3& operator-(const Vector3 &right){
		Vector3 vResult;
		vResult.x = x - right.x;
		vResult.y = y - right.y;
		vResult.z = z - right.z;
		return vResult;
	}
	//Add vector
	Vector3& operator+(const Vector3 &right){
		Vector3 vResult;
		vResult.x = x + right.x;
		vResult.y = y + right.y;
		vResult.z = z + right.z;
		return vResult;
	}
	//Multiplied by constant k
	Vector3& operator*(int k){
		Vector3 vResult;
		vResult.x = x * k;
		vResult.y = y * k;
		vResult.z = z * k;
		return vResult;
	}
	Vector3& normalize(){
		float L = (float) Length();
		Vector3 vResult;
		vResult.xF /= L;
		vResult.yF /= L;
		vResult.zF /= L;
		return vResult;
	}
	int DotProduct(const Vector3 &v1, const Vector3 &v2){
		return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
	}
	Vector3& CrossProduct(const Vector3 &v1, const Vector3 &v2){
		Vector3 vResult;
		vResult.x = v1.y * v2.z - v1.z * v2.y;
		vResult.y = v1.z * v2.x - v1.x * v2.z;
		vResult.z = v1.x * v2.y - v1.y * v2.x;
		return vResult;
	}

	//Magnitude of the vector
	double Length(){
		return sqrt( (double) ((x*x) + (y*y) + (z*z)));
	}
};

#endif