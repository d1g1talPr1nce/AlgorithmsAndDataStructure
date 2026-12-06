/*!
 * \file   tree_extra.h
 * \brief  Další funkce binárního vyhledávacího stromu (BST).
 *         Používá tvůj tree.c (Init, Insert, Clear...).
 *
 *  Obecná rada: strom je REKURZIVNÍ struktura (uzel + levý podstrom + pravý
 *  podstrom). Veřejné funkce berou Tree, ale rekurze potřebuje TreeNode*.
 *  Proto si v tree_extra.c napiš STATICKOU pomocnou funkci, která bere uzel,
 *  a veřejná funkce ji jen zavolá s tree.root  (přesně jako tvůj processNode).
 */
#ifndef TREE_EXTRA_H
#define TREE_EXTRA_H

#include "include/tree.h"

/*! ★☆☆  Vrátí ukazatel na data NEJMENŠÍHO prvku stromu, prázdný strom -> NULL.
 *  Bez rekurze, stačí jeden cyklus.  Kudy vede cesta k nejmenšímu? */
const Data_t *Tree_Min(Tree tree);

/*! ★☆☆  Vrátí výšku stromu = počet uzlů na NEJDELŠÍ cestě od kořene k listu.
 *  Prázdný strom -> 0, jen kořen -> 1.
 *  Rekurzivně: výška uzlu = 1 + větší z výšek obou podstromů. */
size_t Tree_Height(Tree tree);

/*! ★☆☆  Vrátí počet LISTŮ (uzlů bez potomků). Prázdný strom -> 0. */
size_t Tree_CountLeaves(Tree tree);

/*! ★★☆  Zapíše data všech uzlů do pole \a arr VZESTUPNĚ seřazená
 *  (pole má místo aspoň na tree.nodeCount prvků).
 *  arr == NULL -> false, jinak true (i pro prázdný strom).
 *  Nápověda: který průchod vrací BST seřazeně?  A jak si rekurze
 *  předává "na jaký index zrovna zapisuju"? (hodnotou to nepůjde…) */
bool Tree_ToArray(Tree tree, Data_t *arr);

#endif
