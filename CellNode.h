#ifndef CELLNODE_H

#define CELLNODE_H
#include <iostream>
#include <cmath>

using std::fabs;
using std::cout;
using std::endl;

#ifndef _CONSOLE
	#define _CONSOLE
#endif 

#pragma region HEURISTIC_FUNC
//#ifndef MANHATTAN
//	#define MANHATTAN
//#endif 

//#ifndef EUCLIDEAN
//	#define EUCLIDEAN
//#endif 

#ifndef DIAGONAL
	#define DIAGONAL
#endif 

#pragma endregion

#ifndef EIGHTDIR
	#define EIGHTDIR
#endif 

#define WORLDSIZE 16  //16x16 grid

class CellNode
{
public:
	//CellNode() : parent(0){}
	CellNode();
	CellNode(const CellNode&);
	CellNode(int x, int z, CellNode *_parent);
	~CellNode();
	CellNode *parent;

    int getX() const{
		return m_xcoord;
	}
	void setX(int val){
		m_xcoord = val;
	}
	int getZ() const{
		return m_zcoord;
	}
	void setZ(int val){
		m_zcoord = val;
	}
	int getId() const{
		return m_id;
	}
	void setId(int val){
		m_id = val;
	}
	void setG(float val) {
		G = val;
	}
	float getG() const{
		return G;
	}
	void setF(float val){
		F = val;
	}
	float getF() const{
		//F = G + H;
		return F;
	}
	void setH(float val){
		H = val;
	}
	float getH(){
		return H;
	}
	void Print(){
		cout << "Cell Node id " <<  m_id <<" F = "<< getF() << endl;
	}

#ifdef MANHATTAN
	//Manhattan Distance heuristic
	float ManhattanDist(CellNode *node2){
		float dx = fabsf((float) (m_xcoord - node2->getX()));
		float dz = fabsf((float) (m_zcoord - node2->getZ()));
		return dx + dz;
	}
#endif

#ifdef EUCLIDEAN
	//Euclidian Squared heuristic
	float EuclidianSquared(CellNode *node2){
		float dx = fabsf((float) (m_xcoord - node2->getX()));
		float dz = fabsf((float) (m_zcoord - node2->getZ()));
		return dx*dx + dz*dz;
	}
#endif

#ifdef DIAGONAL
	//Diagonal heuristic
	float DiagonalHeuristic(CellNode *node2){
		float dx = fabsf((float) (m_xcoord - node2->getX()));
		float dz = fabsf((float) (m_zcoord - node2->getZ()));
		return (dx > dz ? dx : dz);
	}
#endif
	bool operator<(const CellNode& node2)const{
		return F < (node2.F);
	}
	bool operator> (const CellNode& node2)const{
		return F > (node2.F);
	}
private:
	int m_xcoord, m_zcoord;
	int m_id;
	float G, H, F; //G = cost, H = heuristc, F = G + H
};

#endif