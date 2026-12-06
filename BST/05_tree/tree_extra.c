/*!
 * \file   tree_extra.c
 * \brief  Tvoje řešení. Pomocné funkce dávej jako static.
 */
#include "tree_extra.h"
#include "mymalloc.h"

static size_t vyskaUzlu(TreeNode *node);
static size_t pocetListu(TreeNode *node);
static void toArrayNode(TreeNode *node, Data_t *arr, size_t *idx);
#define UNUSED(x) (void)x

const Data_t *Tree_Min(Tree tree)
{
  if(tree.nodeCount == 0) return NULL;
  TreeNode *tmp = tree.root;
  TreeNode *target = NULL;
  while(tmp != NULL){
  	target = tmp;
	tmp = tmp->left;
  }
  return &target->data;
  
}

size_t Tree_Height(Tree tree)
{
 return vyskaUzlu(tree.root);
}

size_t Tree_CountLeaves(Tree tree)
{
  return pocetListu(tree.root);
}

bool Tree_ToArray(Tree tree, Data_t *arr)
{
	if(arr == NULL) return false;
	size_t idx = 0;
	toArrayNode(tree.root, arr, &idx);
	return true;

}

static size_t vyskaUzlu(TreeNode *node){
if(node == NULL) return 0;
size_t vlevo = vyskaUzlu(node->left);
size_t vpravo = vyskaUzlu(node->right);
if(vlevo > vpravo){
	return 1+vlevo;
}
return 1+vpravo;
}


static size_t pocetListu(TreeNode *node){
if(node == NULL) return 0;

if(node->left == NULL && node->right == NULL){
return 1;
}
size_t vlevo = pocetListu(node->left);
size_t vpravo = pocetListu(node->right);
return vlevo + vpravo;

}

static void toArrayNode(TreeNode *node, Data_t *arr, size_t *idx){
if(node == NULL) return;

toArrayNode(node->left,arr,idx);
arr[*idx] = node->data;
(*idx)++;
toArrayNode(node->right,arr,idx);
}
