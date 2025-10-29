#include "CellNode.h"

CellNode::CellNode() :parent(0){

}

CellNode::CellNode(int x, int z, CellNode *_p = 0 ) : 
  m_xcoord(x), m_zcoord(z){
	parent = _p;
	setG(0);
	setH(0);
	setF(H + G);
	setId(z*WORLDSIZE + x);
}

CellNode::CellNode(const CellNode &n){
	this->F = n.F;
	this->G = n.G;
	this->H = n.H;
	this->m_xcoord = n.m_xcoord;
	this->m_zcoord = n.m_zcoord;
	this->m_id = n.m_id;
}
CellNode::~CellNode(){

}