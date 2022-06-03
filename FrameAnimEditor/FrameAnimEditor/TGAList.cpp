#pragma once

#include "pch.h"

#include "TGAList.h"
#include "TGAImage.h"

typedef struct Node Node;

struct Node
{
	TGAImage* pImage;
	Node* next;
};

void InitTGAList(Node* pNode)
{
	pNode = new Node;
}

void DestroyTGAList(Node* pNode)
{
	Node* 
}

void AddTGAImage(Node* pNode, TGAImage* next)