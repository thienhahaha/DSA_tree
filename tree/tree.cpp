#include <iostream>
#include <vector>
#include <queue>


// CAY NHI PHAN

typedef struct Node_Binary_Tree {
	int data;
	Node_Binary_Tree* left;
	Node_Binary_Tree* right;

} Node_Binary_Tree;

Node_Binary_Tree* createNode_Binary_Tree(int data) {
	Node_Binary_Tree* p = new Node_Binary_Tree;
	p->left = NULL;
	p->right = NULL;

	return p;
}


// CAY NHI PHAN TIM KIEM


typedef struct Node_Binary_Search_Tree {
	int data;
	Node_Binary_Search_Tree* left;
	Node_Binary_Search_Tree* right;

} Node_Binary_Search_Tree;

Node_Binary_Search_Tree* createNode_Binary_Search_Tree(int data) {
	Node_Binary_Search_Tree* p = new Node_Binary_Search_Tree;
	p->data = data;
	p->left = NULL;
	p->right = NULL;

	return p;
}

Node_Binary_Search_Tree* insertNode_Binary_Search_Tree(Node_Binary_Search_Tree* p_root, Node_Binary_Search_Tree* p_cur) {
	if (p_root == NULL) return createNode_Binary_Search_Tree(p_cur->data);

	if (p_cur->data <= p_root->data) p_root->left = insertNode_Binary_Search_Tree(p_root->left, p_cur);
	else p_root->right = insertNode_Binary_Search_Tree(p_root->right, p_cur);

	return p_root;
}

void deleteNode_Binary_Search_Tree(Node_Binary_Search_Tree*& p_root, int data) {
	if (p_root == NULL) return;

	if (p_root->data > data) deleteNode_Binary_Search_Tree(p_root->left, data);
	else if (p_root->data < data) deleteNode_Binary_Search_Tree(p_root->right, data);
	else {
		if (p_root->left == NULL && p_root->right != NULL) {
			// neu Node can xoa chi co lien ket right
			Node_Binary_Search_Tree* p_temp = p_root;

			p_root = p_root->right; // gan vao lien ket right cua Node cha p_root
			delete p_temp;
		}
		else if (p_root->left != NULL && p_root->right == NULL) {
			// neu Node can xoa chi co lien ket left
			Node_Binary_Search_Tree* p_temp = p_root;

			p_root = p_root->left; // gan vao lien ket left cua Node cha p_root
			delete p_temp;
		}
		else if (p_root->left != NULL && p_root->right != NULL) {
			// co ca left va right: lay nut nho nhat ben phai (inorder successor) thay cho p_root
			Node_Binary_Search_Tree* p_min = findMin_Binary_Search_Tree(p_root->right);
			Node_Binary_Search_Tree* p_temp = p_root;

			// tim cha cua p_min
			Node_Binary_Search_Tree* p_parent = p_root; // p_min chi co 1 con ben phai hoac ko co con nao
			if (p_root->right != p_min) {
				p_parent = p_root->right;
				while (p_parent->left != p_min) p_parent = p_parent->left;
			}

			// thao p_min khoi vi tri cu, noi con phai cua p_min vao cha
			if (p_parent == p_root) p_parent->right = p_min->right;
			else p_parent->left = p_min->right;

			// p_min thay vao vi tri cua p_root
			p_min->left = p_root->left;
			p_min->right = p_root->right; // gan SAU khi thao, vi p_root->right co the vua doi
			p_root = p_min;

			delete p_temp;
		}
		else {
			// ko co lien ket con nao cua Node can xoa

			Node_Binary_Search_Tree* p_temp = p_root;
			p_root = NULL;

			delete p_temp;
		}
	}
 }

Node_Binary_Search_Tree* findMin_Binary_Search_Tree(Node_Binary_Search_Tree* p_root) {
	if (p_root == NULL) return NULL;

	while (p_root->left != NULL) p_root = p_root->left;

	return p_root;
}

Node_Binary_Search_Tree* findMax_Binary_Search_Tree(Node_Binary_Search_Tree* p_root) {
	if (p_root == NULL) return NULL;

	while (p_root->right != NULL) p_root = p_root->right;

	return p_root;
}

Node_Binary_Search_Tree* searchNode_Binary_Search_Tree(Node_Binary_Search_Tree* p_root, int data) {
	Node_Binary_Search_Tree* p_cur = p_root;

	while (p_cur != NULL) {
		if (p_cur->data = data) return p_cur;
		else if (p_cur->data > data) p_cur = p_cur->left;
		else p_cur = p_cur->right;
	}

	return NULL;
}


// THUAT TOAN DUYET CAY NHI PHAN


void preOrder(Node_Binary_Tree* p_root, std::vector<Node_Binary_Tree>& result) { // NLR
	// goc -> trai -> phai
	// tra ve danh sach Node doc theo thu tu
	if (p_root == NULL) return;

	result.push_back(*p_root);
	preOrder(p_root->left, result);
	preOrder(p_root->right, result);
}

void inOrder(Node_Binary_Tree* p_root, std::vector<Node_Binary_Tree>& result) { // LNR
	// trai -> goc -> phai
	// neu la BST thi tra ve mang sap xep
	if (p_root == NULL) return;

	inOrder(p_root->left, result);
	result.push_back(*p_root);
	inOrder(p_root->right, result);
}

void postOrder(Node_Binary_Tree* p_root, std::vector<Node_Binary_Tree>& result) { // LRN
	// trai -> phai -> goc
	if (p_root == NULL) return;

	postOrder(p_root->left, result);
	postOrder(p_root->right, result);
	result.push_back(*p_root);
}

void levelOrder(Node_Binary_Tree* p_root, std::vector<Node_Binary_Tree>& result) { // BFS
	if (p_root == NULL) return;

	std::queue<Node_Binary_Tree*> q;
	q.push(p_root);

	while (!q.empty()) {
		Node_Binary_Tree* p_cur = q.front();
		q.pop();

		result.push_back(*p_cur);

		if (p_cur->left != NULL) q.push(p_cur->left);
		if (p_cur->right != NULL) q.push(p_cur->right);
	}
}


// CAY NHI PHAN TIM KIEM CAN BANG


class Node_BST_AVL {
public:
	int data;
	int height = 1;
	Node_BST_AVL* left = NULL;
	Node_BST_AVL* right = NULL;

	Node_BST_AVL(int data);
	~Node_BST_AVL();
};


Node_BST_AVL::Node_BST_AVL(int data) { // init
	this->data = data;
}


Node_BST_AVL::~Node_BST_AVL() { // delete
	delete left;
	delete right;
}


int getHeight(Node_BST_AVL* p_node) {
	if (p_node == NULL) return 0;

	return p_node->height;
}


int getBalance(Node_BST_AVL* p_node) {
	if (p_node == NULL) return 0;

	return getHeight(p_node->left) - getHeight(p_node->right);
}


void updateHeight(Node_BST_AVL* p_node) {
	if (p_node == NULL) return;

	int h_left = getHeight(p_node->left);
	int h_right = getHeight(p_node->right);

	if (h_left > h_right) p_node->height = h_left + 1;
	else p_node->height = h_right + 1;
}


Node_BST_AVL* rotateRight(Node_BST_AVL* p_node) { // dua tk p_left len thay the cho p_node
	Node_BST_AVL* p_left = p_node->left;
	p_node->left = p_left->right;
	p_left->right = p_node;

	updateHeight(p_node);
	updateHeight(p_left);

	return p_left;
}


Node_BST_AVL* rotateLeft(Node_BST_AVL* p_node) { // dua tk p_right len thay the cho p_node
	Node_BST_AVL* p_right = p_node->right;
	p_node->right = p_right->left;
	p_right->left = p_node;

	updateHeight(p_node);
	updateHeight(p_right);

	return p_right;
}


Node_BST_AVL* balance(Node_BST_AVL* p_node) {
	updateHeight(p_node);
	int bf = getBalance(p_node);

	if (bf > 1) {
		// cay dang lech trai-trai
		if (getBalance(p_node->left) >= 0) return rotateRight(p_node);

		// cay dang lech trai-phai
		else {
			p_node->left = rotateLeft(p_node->left);
			return rotateRight(p_node); // lien tuc can bang tu duoi day roi moi len dinh dan dan
		}
	}
	else if (bf < -1) {
		// cay dang lech phai-phai
		if (getBalance(p_node->right) <= 0) return rotateLeft(p_node);
		// cay dang lech phai-trai
		else {
			p_node->right = rotateRight(p_node->right);
			return rotateLeft(p_node); // lien tuc can bang tu duoi day roi moi len dinh dan dan
		}
	}

	return p_node;
}


Node_BST_AVL* insertNode_BST_AVL(Node_BST_AVL* p_root, int data) {
	if (p_root == NULL) return new Node_BST_AVL(data);

	if (data < p_root->data) p_root->left = insertNode_BST_AVL(p_root->left, data);
	else if (data > p_root->data) p_root->right = insertNode_BST_AVL(p_root->right, data);
	else return p_root;// ko cho phep trung lap

	return balance(p_root);
}


Node_BST_AVL* deleteNode_BST_AVL(Node_BST_AVL* p_root, int data) {
	if (p_root == NULL) return NULL;

	if (data < p_root->data) p_root->left = deleteNode_BST_AVL(p_root->left, data);
	else if (data > p_root->data) p_root->right = deleteNode_BST_AVL(p_root->right, data);
	else {
		
	}

	return balance(p_root);
}



int main() {


	return 0;
}

// chx hoan thien