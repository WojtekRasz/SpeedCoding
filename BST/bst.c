#include "BST.h"

#include <stdio.h>
#include <stdlib.h>

Node NIL_NODE;
Node* NIL = &NIL_NODE;

Node new_node(const int val) {
    const Node x = {val, NIL, NIL, NIL};
    return x;
}

int which_child(const Node* node) {
    const Node* p = node->parent;
    if (p == NIL) return 0;
    if (p->right == node) return 1;
    else return -1;
}

Node* succ(const Node* node) {
    Node* x = node->right;
    while (x != NIL && x->left != NIL) {
        x = x->left;
    }
    return x;
}

BST_Tree empty_tree() {
    BST_Tree t = {NIL};
    return t;
}

void insert(BST_Tree* tree, const int val) {
    Node* x = tree->root;
    Node* prev = NIL;
    int dir = 0;
    unsigned int h = 0;
    while (x != NIL) {
        prev = x;
        h ++;
        if (val < x->val) {
            x = x->left;
            dir = -1;
        }
        else if (val > x->val) {
            x = x->right;
            dir = 1;
        }
        else {
            return;
        }
    }
    Node y = new_node(val);
    y.parent = prev;
    h++;
    if (dir == 0) {
        *(tree->root) = y;
    }
    else if (dir == -1) {
        *(prev->left) = y;
    }
    else {
        *(prev->right) = y;
    }

    /*if (h > tree->height) {
        tree->height = h;
    }*/
}

bool search(const BST_Tree* tree, const int val) {
    Node* x = tree->root;
    while (x != NIL) {
        if (val < x->val) {
            x = x->left;
        }
        else if (val > x->val) {
            x = x->right;
        }
        else {
            return true;
        }
    }

    return false;
}

void delete_node(BST_Tree* tree, Node* node) {
    bool has_left_child = node->left != NIL;
    bool has_right_child = node->right != NIL;
    int dir = which_child(node);

    if (!has_left_child && !has_right_child) {
        if (dir == 0) {
            tree->root = NIL;
        }
    }
    else if (!has_left_child) {
        if (dir == 0) {
            tree->root = node->right;
            node->left->parent = NIL;
        }
        else if (dir == -1) {
            node->parent->left = node->right;
            node->right->parent = node->parent;
        }
        else {
            node->parent->right = node->right;
            node->right->parent = node->parent;
        }
    }
    else if (!has_right_child) {
        if (dir == 0) {
            tree->root = node->left;
            node->left->parent = NIL;
        }
        else if (dir == -1) {
            node->parent->left = node->left;
            node->left->parent = node->parent;
        }
        else {
            node->parent->right = node->left;
            node->left->parent = node->parent;
        }
    }
    else {
        Node * s = succ(node);

        s->parent->left = s->right;

        if (dir == 0) {
            tree->root = s;
            s->parent = node->parent;
        }
        else if (dir == -1) {
            node->parent->left = s;
            s->parent = node->parent;
        }
        else {
            node->parent->right = s;
            s->parent = node->parent;
        }
    }

    free(node);
}

bool delete(BST_Tree* tree, const int val) {
    Node* x = tree->root;
    while (x != NIL) {
        if (val < x->val) {
            x = x->left;
        }
        else if (val > x->val) {
            x = x->right;
        }
        else {
            delete_node(tree, x);
            return true;
        }
    }
    return false;
}

void inorder_print_from_node(const Node* node) {
    if (node == NIL) return;
    inorder_print_from_node(node->left);
    printf(" %d ", node->val);
    inorder_print_from_node(node->right);
}

void inorder_print(const BST_Tree* tree) {
    inorder_print_from_node(tree->root);
}
