#include <iostream>
#include <cstdlib>
#include <time.h>

#include "CellNode.h"
#include "BHeap.h"

using namespace std;

int main2(int argc, char *argv[]){

	srand(time(NULL));			//seed the random number generator

	//BHeap<CellNode *> bHeapCell;
	BHeap<CellNode> bHeapCell;
	//Create 10 Cell Node and print them
	for(int c = 1; c <= 10 ; c++){
		cout << "Add new Cell :  ";
		/*
		CellNode cell;
		cell.setId( 1 + rand() % 100);
		cell.setF( 1+rand() %10 * 3.0f);
		cell.Print();
		bHeapCell.Add(cell);
		*/
		CellNode *cell =new CellNode;
		cell->setId( 1 + rand() % 100);
		cell->setF( 1+rand() %10 * 3.0f);
		cell->Print();
		bHeapCell.Add(*cell);
	}

	while( ! bHeapCell.isEmpty()){
		//CellNode *cellRem = bHeapCell.Remove();
		CellNode cellRem = bHeapCell.Remove();
		cout <<"Removed cell : " ;
		//cellRem->Print();
		cellRem.Print();
	}
	return 0;
}