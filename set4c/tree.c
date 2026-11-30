#include <stdlib.h>
#include "tree.h"

struct Node {
    int value;
    Node *left, *right;
};

struct Tree {
    int size;
    Node *root;
};

Tree* tree_create(void) {
    Tree *tree = malloc(sizeof(Tree));
    tree->size = 0;
    tree->root = NULL;

    return tree;
}

void tree_insert(Tree *tree, int value) {
    Node *node = malloc(sizeof(Node));
    
    node->value = value;
    node->left = NULL;
    node->right = NULL;
    
    
    if (tree->size == 0) {
        tree->root = node;    
        tree->size++;
        return;
    }

    Node *cur = tree->root;

    while(1) {
        if (node->value < cur->value) {
            if (cur->left != NULL) {
                cur = cur->left;
                continue;
            }

            cur->left = node;
            tree->size++;
            break;
        } else if (node->value > cur->value) {
            if (cur->right != NULL) {
                cur = cur->right;
                continue;
            }

            cur->right = node;
            tree->size++;
            break;
        } else {
            free(node);
            return;
        }
    }
}

void tree_remove(Tree *tree, int value) {
    Node *cur_node = tree->root;
    Node *parent = NULL;

    // find node first
    while (cur_node != NULL) {
        if (value < cur_node->value) {
            parent = cur_node;
            cur_node = parent->left;
            continue;
        } else if (value > cur_node->value) {
            parent = cur_node;
            cur_node = parent->right;
            continue;
        } else {
            break;
        }
    }

    if (cur_node == NULL) return;

    // node has one child at most
    if (cur_node->left == NULL || cur_node->right == NULL) {
        Node *child = NULL;

        if (cur_node->left != NULL) {
            child = cur_node->left;
        } else {
            child = cur_node->right;
        }

        if (parent != NULL) {
            if (cur_node->value < parent->value) {
                parent->left = child;
            } else {
                parent->right = child;
            }
        } else {
            tree->root = child;
        }

        free(cur_node);
    } else {
        Node *next_higher = cur_node->right;
        Node *next_parent = NULL;

        while (next_higher->left != NULL) {
            next_parent = next_higher;
            next_higher = next_higher->left;
        }

        cur_node->value = next_higher->value;

        if (next_parent != NULL) {
            next_parent->left = next_higher->right;
        } else {
            cur_node->right = next_higher->right;
        }

        free(next_higher);
    }

    tree->size--;
}

int tree_check(Tree *tree, int value) {
    Node *node = tree->root;

    while(node != NULL) {
        if (value < node->value) {
            // parent = node;
            node = node->left;
            continue;
        } else if (value > node->value) {
            // parent = node;
            node = node->right;
            continue;
        } else {
            break;
        }
    }

    if (node != NULL) {
        return 1;
    }

    return 0;
}

int* tree_min(Tree *tree) {
    Node *res = tree->root;

    while (res->left != NULL) {
        res = res->left;
    }

    return &res->value;
}

int* tree_max(Tree *tree) {
    Node *res = tree->root;

    while (res->right != NULL) {
        res = res->right;
    }
    
    return &(res->value);
}

int* tree_find(Tree *tree, int value) {
    Node *node = tree->root;
    Node *best_val = NULL;
    
    // find value
    while(node != NULL) {
        if (value < node->value) {
            best_val = node;
            node = node->left;
            continue;
        } else if (value > node->value) {
            node = node->right;
            continue;
        } else {
            best_val = node;
            break;
        }
    }

    if (best_val != NULL) {
        return &best_val->value;
    }

    return NULL;
}

int tree_size(Tree *tree) {
    return tree->size;
}

void tree_free(Tree *tree) {
    if (tree == NULL) return;
    
    if (tree->root != NULL) node_free(tree->root);
    
    free(tree);
}

void node_free(Node *node) {
    Node* left = node->left;
    Node* right = node->right;

    if (left != NULL) {
        node_free(left);
    }

    if (right != NULL) {
        node_free(right);
    }

    free(node);
}