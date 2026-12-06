/*!
 * \file       tree.c
 * \author     Ondřej Ševčík
 * \date       6/2019
 * \brief      Source file for binary tree
 * **********************************************************************
 * \attention
 * &copy; Copyright (c) 2022 FAI UTB. All rights reserved.
 *
 * Unauthorized copying of this file, via any medium is strictly prohibited
 * Proprietary and confidential
 */

/* Includes --------------------------------------------------------------------------------------*/
#include "include/tree.h"
#include "data.h"
#include "mymalloc.h"
#include <stdbool.h>

/* Private types ---------------------------------------------------------------------------------*/
/* Private macros --------------------------------------------------------------------------------*/
#define UNUSED(x) (void)x

/* Private variables -----------------------------------------------------------------------------*/
/* Private function declarations -----------------------------------------------------------------*/
/* Sem si deklaruj vlastní static pomocné funkce (např. rekurzivní průchod uzly). */

static void destroy_node(TreeNode *node);
static TreeNode* insertNode(TreeNode *node, const Data_t data, bool  *inserted);
static TreeNode* deletedNode(TreeNode *node, const Data_t data, bool *deleted);
static TreeNode* findNode(TreeNode *node, const Data_t data);
static void process_node(TreeNode *node, TreeNodeProc proc, TreeProcessMode mode);
/* Exported functions definitions ----------------------------------------------------------------*/

bool Tree_Init(Tree *const tree)
{
  if(tree == NULL) return false;
  tree->nodeCount = 0;
  tree->root = NULL;
  return true;
}

void Tree_Clear(Tree *const tree)
{
  if(tree == NULL) return;
  destroy_node(tree->root);
  tree->root = NULL;
  tree->nodeCount = 0;
}

bool Tree_Insert(Tree *const tree, const Data_t data)
{
 bool inserted = false;
 if(tree == NULL){
 return false;
 }
 
 tree->root = insertNode(tree->root, data, &inserted);
 if(inserted) tree->nodeCount++;
 return inserted;
}


void Tree_Delete(Tree *const tree, const Data_t data)
{
	bool deleted = false;
	if(tree == NULL) return;
	tree->root = deletedNode(tree->root, data, &deleted);
	if(deleted) tree->nodeCount--;
}

const Data_t *Tree_Get_Data(const TreeNode *const node)
{
 if(node == NULL) return NULL;
 return &node->data;
}

TreeNode *Tree_Find_Node(Tree tree, const Data_t data)
{
if(tree.root == NULL) return NULL; 
return findNode(tree.root, data);

}

size_t Tree_Get_Count(Tree tree)
{
 return tree.nodeCount;
}

void Tree_Process(Tree tree, TreeNodeProc proc, TreeProcessMode mode)
{

if(proc == NULL) return;
process_node(tree.root, proc, mode);

}

/* Private function definitions ------------------------------------------------------------------*/

static void destroy_node(TreeNode *node)
{
 if(node == NULL) return;
 destroy_node(node->left);
 destroy_node(node->right);
 myFree(node);

}

static TreeNode *insertNode(TreeNode *node, const Data_t data, bool *inserted)
{
 if(node == NULL){
 *inserted = true;
 TreeNode *newNode = myMalloc(sizeof(TreeNode));
 if(newNode == NULL){
	*inserted = false; return NULL;}
 newNode->data = data;
 newNode->left = NULL;
 newNode->right = NULL;
 return newNode;
 }

 if(Data_Cmp(&node->data, &data) == 0){
 	 *inserted = false;
	 return node;
 }

if(Data_Cmp(&node->data,&data) < 0){
 	node->right = insertNode(node->right, data, inserted);
 }else 
{
        node->left = insertNode(node->left, data, inserted);
}
return node;
}


static TreeNode *deletedNode(TreeNode *node, const Data_t data, bool *deleted)
{
 if(node == NULL){
 *deleted = false;
 return NULL;
 }
 if(Data_Cmp(&node->data,&data) == 0){
  if(node->left == NULL && node->right == NULL){
	myFree(node);
	*deleted = true;
	return NULL;
	}	
  if(node->left == NULL){
   TreeNode *child = node->right;
   myFree(node);
   *deleted = true;
   return child;
  }
  if(node->right == NULL){
  	TreeNode *child = node->left;
	myFree(node);
	*deleted = true;
	return child;
  }
  TreeNode *maxLeft = node->left;
  while(maxLeft->right != NULL){
   maxLeft = maxLeft->right;
  }
  node->data = maxLeft->data;
  node->left = deletedNode(node->left, maxLeft->data, deleted);
  *deleted = true;
  return node;
 }


 if(Data_Cmp(&node->data, &data) < 0){
   node->right = deletedNode(node->right, data, deleted);
 }else
{
  node->left = deletedNode(node->left, data, deleted);
}
return node;
}


static TreeNode *findNode(TreeNode *node, const Data_t data){
if(node == NULL) return NULL;
int cmp = Data_Cmp(&node->data, &data);
if(cmp == 0) return node;
if(cmp < 0) return findNode(node->right, data);
return findNode(node->left, data);

}

static void process_node(TreeNode *node, TreeNodeProc proc, TreeProcessMode mode){

if(node == NULL) return;
if(mode == PRE_ORDER) proc(node);
process_node(node->left, proc,mode);
if(mode == IN_ORDER) proc(node);
process_node(node->right,proc,mode);
if(mode == POST_ORDER) proc(node);


}

