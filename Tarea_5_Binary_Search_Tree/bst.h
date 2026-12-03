#ifndef BST_H
#define BST_H

#include <iostream>
#include <sstream>
#include <cstring>
#include <string>

using namespace std;

template <class T> class BST;

template <class T>
class TreeNode {
private:
    TreeNode(T);
    TreeNode(T, TreeNode<T>*, TreeNode<T>*);
    TreeNode(const TreeNode<T>&);

    void add(T);
    void removeChilds();
    void preorder(stringstream&) const;
    void inorder(stringstream&) const;
    void postorder(stringstream&) const;
    void level_by_level(stringstream&, int) const;
    int height() const;

    T value;
    TreeNode<T>* left;
    TreeNode<T>* right;

    friend class BST<T>;
};

template <class T>
TreeNode<T>::TreeNode(T val) : value(val), left(0), right(0) {}

template <class T>
TreeNode<T>::TreeNode(T val, TreeNode<T>* lft, TreeNode<T>* rgt) : value(val), left(lft), right(rgt) {}

template <class T>
TreeNode<T>::TreeNode(const TreeNode<T>& source) : value(source.value), left(source.left), right(source.right) {}

template <class T>
void TreeNode<T>::add(T valor) {
	if (valor < value) {
		if (left != 0) {
			left -> add(valor);
		}
		else {
			left = new TreeNode<T>(valor);
		}
	}
	else {
		if (right != 0) {
			right -> add(valor);
		}
		else {
			right = new TreeNode<T>(valor);
		}
	}
}

template <class T>
void TreeNode<T>::removeChilds() {
	if (left != 0) {
		left -> removeChilds();
		delete left;
		left = 0;
	}
	if (right != 0) {
		right -> removeChilds();
		delete right;
		right = 0;
	}
}

template <class T>
void TreeNode<T>::preorder(stringstream& aux) const {
	if (aux.tellp() != 1) {
		aux << " ";
	}
	aux << value;
	if (left != 0) {
		left -> preorder(aux);
	}
	if (right != 0) {
		right -> preorder(aux);
	}
}

template <class T>
void TreeNode<T>::inorder(stringstream& aux) const {
	if (left != 0) {
		left -> inorder(aux);
	}
	if (aux.tellp() != 1) {
		aux << " ";
	}
	aux << value;
	if (right != 0) {
		right -> inorder(aux);
	}
}

template <class T>
void TreeNode<T>::postorder(stringstream& aux) const {
	if (left != 0) {
		left -> postorder(aux);
	}
	if (right != 0) {
		right -> postorder(aux);
	}
	if (aux.tellp() != 1) {
		aux << " ";
	}
	aux << value;
}

template <class T>
void TreeNode<T>::level_by_level(stringstream& aux, int level) const {
	if (level == 1) {
		if (aux.tellp() != 1) {
			aux << " ";
		}
		aux << value;
	}
	else {
		if (left != 0) {
			left -> level_by_level(aux, level - 1);
		}
		if (right != 0) {
			right -> level_by_level(aux, level - 1);
		}
	}
}

template <class T>
int TreeNode<T>::height() const {
	int lheight = 0;
	int rheight = 0;
	int mayor;


	if (left != 0) {
		lheight = left -> height();
	}
	if (right != 0) {
		rheight = right -> height();
	}

	if (lheight > rheight) {
    	mayor = lheight;
	}
	else {
		mayor = rheight;
	}
	return 1 + mayor;
}

template <class T>
class BST {
public:
    BST();
    ~BST();

    bool empty() const;
    void clear();
    void add(T);

	string visit() const;
    int height() const;
    string ancestors(T) const;
    int whatlevelamI(T) const;

private:
    TreeNode<T> *root;
};

template <class T>
BST<T>::BST() : root(0) {}

template <class T>
BST<T>::~BST() {clear();}


template <class T>
bool BST<T>::empty() const {
    return (root == 0);
}

template <class T>
void BST<T>::clear() {
	if (root != 0) {
		root -> removeChilds();
		delete root;
		root = 0;
	}
}


template <class T>
void BST<T>::add(T valor) {
    if (empty()) {
        root = new TreeNode<T>(valor);
    }
    else {
        root -> add(valor);
    }
}


template <class T>
string BST<T>::visit() const {
	std::stringstream pre, ino, post, levels;
	int h = height();

	pre << "[";
	ino << "[";
	post << "[";
	levels << "[";

	if (!empty()) {
		root -> preorder(pre);
		root -> inorder(ino);
		root -> postorder(post);

		for (int i = 1; i <= h; i++) {
			root -> level_by_level(levels, i);
		}
	}

	pre << "]";
	ino << "]";
	post << "]";
	levels << "]";

	return pre.str() + "\n" + ino.str() + "\n" + post.str() + "\n" + levels.str();
}


template <class T>
int BST<T>::height() const {
    if (empty()) {
        return 0;
    }
    return root -> height();
}

template <class T>
string BST<T>::ancestors(T valor) const {
	std::stringstream aux;
	TreeNode<T> *p = root;

	aux << "[";
	while (p != 0 && p -> value != valor) {
		if (aux.tellp() != 1) {
			aux << " ";
		}
		aux << p -> value;
		if (valor < p -> value) {
			p = p -> left;
		}
		else {
			p = p -> right;
		}
	}

	if (p == 0) {
		return "[]";
	}
	aux << "]";
	return aux.str();
}

template <class T>
int BST<T>::whatlevelamI(T valor) const {
	TreeNode<T> *p = root;
	int level = 1;

	while (p != 0) {
		if (p -> value == valor) {
			return level;
		}
		if (valor < p -> value) {
			p = p -> left;
		}
		else {
			p = p -> right;
		}
		level++;
	}
	return 0;
}

#endif
