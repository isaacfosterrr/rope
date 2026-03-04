#include <stdlib.h>
#include <time.h>
#include <stdio.h>

typedef char Val_type;

typedef struct Node {
    Val_type val;
    int priority;
    int size;
    struct Node* left;
    struct Node* right;
} Node;



Node* new_node(Val_type val) {
    Node* n = malloc(sizeof(Node));
    n->val = val;
    n->priority = rand();
    n->left = NULL;
    n->right = NULL;
    n->size = 1;
    return n;
}


int node_size(Node* node) {
	if (node) {
		return node->size;
	} else {
		return 0;
	}
}

void update_size(Node* node) {
	node->size = node_size(node->left) + node_size(node->right) + 1;
}


Node* merge(Node* left, Node* right) {
	if (!left) return right;
	if (!right) return left;
	
	if (left->priority > right->priority) {
		left->right = merge(left->right, right);
		update_size(left);
		return left;
	} else {
		right->left = merge(left, right->left);
		update_size(right);
		return right;
	}
	
}

Node* build(char* s) {
    Node* root = NULL;
    for (int i = 0; s[i]; i++) {
        root = merge(root, new_node(s[i]));
    }
    return root;
}
void split(Node* node, int k, Node** left, Node** right) {
	if (!node) {
		*left = NULL;
		*right = NULL;
		return;
	}
	int left_size = node_size(node->left);
	if (k <= left_size) {
		split(node->left, k, left, &node->left);
		update_size(node);
		*right = node;
	} else {
		split(node->right, k - left_size - 1, &node->right, right);
		update_size(node);
		*left = node;
	}
}
void print_tree(Node* root) {
    if (!root) return;
    print_tree(root->left);
    putchar(root->val);
    print_tree(root->right);
}

Node* rope_op(Node* root, int i, int j, int k) {
    Node *left, *mid, *right, *rest, *rest_l, *rest_r;
    split(root, i, &left, &mid);
    
    
    split(mid, j - i + 1, &mid, &right);

    
    
    rest = merge(left, right);
    split(rest, k, &rest_l, &rest_r);
    Node* result = merge(rest_l, mid);
    result = merge(result, rest_r);
    return result;
}

void free_tree(Node* root) {
    if (root == NULL) {
        return;
    } 
    free_tree(root->left);
    free_tree(root->right);
    free(root);
}