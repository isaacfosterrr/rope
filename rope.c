#include <stdlib.h>
#include <time.h>

typedef char Val_type;

typedef struct Node {
    Val_type val;
    int priority;
    int size;
    struct Node* left;
    struct Node* right;
} Node;



Node* new_node(Value val) {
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
		right->left = merge(right->left, left);
		update_size(right);
		return right;
	}
	
}

void split(Node* root, int k, Node** left, Node** right) {
	
	