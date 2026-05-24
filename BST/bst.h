#ifndef BST_BST_H
#define BST_BST_H
#include <stddef.h>
#include <stdbool.h>

typedef struct Node {
    int val;
    struct Node* left;
    struct Node* right;
    struct Node* parent;
} Node;

typedef struct BST_Tree {
    Node* root;
    //unsigned int height;
} BST_Tree;

BST_Tree empty_tree();

void insert(BST_Tree* tree, int val);
bool search(const BST_Tree* tree, int val);
bool delete(BST_Tree* tree, int val);
void inorder_print(const BST_Tree* tree);



#endif //BST_BST_H