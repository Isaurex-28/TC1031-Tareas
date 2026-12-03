

#ifndef SplayTree_H_
#define SplayTree_H_

#include <string>
#include <sstream>
#include <iostream>

template <class T> class SplayTree;

template <class T>
class Node {
private:
	T value;
	Node *left, *right, *parent;

	Node<T>* succesor();
	Node<T>* rot_right(Node<T>*);
	Node<T>* rot_left(Node<T>*);

public:
	Node(T);
	Node(T, Node<T>*, Node<T>* ,Node<T>*);
	Node<T>* add(T);
	Node<T>* find(T);
	Node<T>* remove(T);
	void removeChilds();
	void inorder(std::stringstream&) const;
	void print_tree(std::stringstream&) const;
	void preorder(std::stringstream&) const;
	Node<T>* splay(Node<T>*, Node<T>*);
	Node<T>* predecesor();
	

	friend class SplayTree<T>;
};

template <class T>
Node<T>::Node(T val) : value(val), left(0), right(0), parent(0) {}

template <class T>
Node<T>::Node(T val, Node<T> *le, Node<T> *ri, Node<T> *p)
	: value(val), left(le), right(ri), parent(p) {}

template <class T>
Node<T>* Node<T>::add(T val) {
	if (val == value) {
		return this;
	}

	if (val < value) {
		if (left != 0) {
			return left->add(val);
		} else {
			left = new Node<T>(val, 0, 0, this); 
			return left;
		}
	} else {
		if (right != 0) {
			return right->add(val);
		} else {
			right = new Node<T>(val, 0, 0, this);
			return right;
		}
	}
}

template <class T>
Node<T>* Node<T>::find(T val) {
	if (val == value) {
		return this;
	}
	if (val < value) {
		if (left != 0) {
			return left->find(val);
		} else {
			return this;
		}
	} else {
		if (right != 0) {
			return right->find(val);
		} else {
			return this;
		}
	}
}

template <class T>
Node<T>* Node<T>::succesor() {
	Node<T> *le, *ri;

	le = left;
	ri = right;

	if (right->left == 0) {
		right = right->right;
		ri->right = 0;
		return ri;
	}

	Node<T> *parent, *child;
	parent = right;
	child = right->left;
	while (child->left != 0) {
		parent = child;
		child = child->left;
	}
	parent->left = child->right;
	child->right = 0;
	return child;
}
template <class T>
Node<T>* Node<T>::remove(T val) {
    Node<T> *nodo = 0;
    Node<T> *to_splay = 0;

    if (val < value && left != 0) {
        if (left->value == val) {
            nodo = left;
            if(nodo->left == 0 && nodo->right == 0){
                left = 0;
                to_splay = this;
            } 
			else if(nodo->right == 0){
                left = nodo->left;
                left->parent = this;
                to_splay = this;
            } 
			else if(nodo->left == 0){
                left = nodo->right;
                left->parent = this;
                to_splay = this;
            } 
			else{
                Node<T>* succ = nodo->succesor();
                if (succ != 0) {
                    succ->left = nodo->left;
                    succ->right = nodo->right;
                    succ->parent = this;
                    if (succ->left) succ->left->parent = succ;
                    if (succ->right) succ->right->parent = succ;
                }
                left = succ;
                to_splay = succ; 
            }
            delete nodo;
            return to_splay;
        } 
		
		else{
            return left -> remove(val);
        }
    }
	else if(val > value && right != 0){

        if(right -> value == val){
            nodo = right;
			
            if (nodo->left == 0 && nodo->right == 0) {
                right = 0;
                to_splay = this;
            } 
			
			else if (nodo->right == 0) {
                right = nodo->left;
                right->parent = this;
                to_splay = this;
            } 
			
			else if (nodo->left == 0) {
                right = nodo->right;
                right->parent = this;
                to_splay = this;
            } 
			
			else {
                Node<T>* succ = nodo->succesor();
                if (succ != 0) {
                    succ->left = nodo->left;
                    succ->right = nodo->right;
                    succ->parent = this;
                    if (succ->left) succ->left->parent = succ;
                    if (succ->right) succ->right->parent = succ;
                }
                right = succ;
                to_splay = succ;
            }
            delete nodo;
            return to_splay;
        } else {
            return right->remove(val);
        }
    }

    return 0; 
}

template <class T>
void Node<T>::removeChilds() {
	if (left != 0) {
		left->removeChilds();
		delete left;
		left = 0;
	}
	if (right != 0) {
		right->removeChilds();
		delete right;
		right = 0;
	}
}

template <class T>
Node<T>* Node<T>::rot_right(Node<T>* x) {
    Node<T>* y = x->left;
    x->left = y->right;
    if (y->right != 0) {
        y->right->parent = x;
    }
    y->right = x;

    y->parent = x->parent;
    x->parent = y;

    if (y->parent != 0) {
        if (y->parent->left == x) {
            y->parent->left = y;
        } else {
            y->parent->right = y;
        }
    }
    return y;
}

template <class T>
Node<T>* Node<T>::rot_left(Node<T>* x) {
    Node<T>* y = x->right;
    x->right = y->left;
    if (y->left != 0) {
        y->left->parent = x;
    }
    y->left = x;

    y->parent = x->parent;
    x->parent = y;

    if (y->parent != 0) {
        if (y->parent->left == x) {
            y->parent->left = y;
        } else {
            y->parent->right = y;
        }
    }
    return y;
}
template <class T>
Node<T>* Node<T>::splay(Node<T>* root, Node<T>* x) {
    while (x->parent != 0) {
        Node<T>* p = x->parent;
        Node<T>* g = p->parent;

        if (g == 0) {
            // Zig simple
            if (p->left == x) {
                rot_right(p);
            } else {
                rot_left(p);
            }
        } else {
            if (g->left == p && p->left == x) {
                // Zig-Zig izquierda
                rot_right(g);
                rot_right(p);
            } else if (g->right == p && p->right == x) {
                // Zig-Zig derecha
                rot_left(g);
                rot_left(p);
            } else if (g->left == p && p->right == x) {
                // Zig-Zag izquierda-derecha
                rot_left(p);
                rot_right(g);
            } else {
                // Zig-Zag derecha-izquierda
                rot_right(p);
                rot_left(g);
            }
        }
    }
    return x;
}

template <class T>
Node<T>* Node<T>::predecesor() {
	Node<T> *le, *ri;

	le = left;
	ri = right;

	if (left == 0) {
		if (right != 0) {
			right = 0;
		}
		return ri;
	}

	if (left->right == 0) {
		left = left->left;
		le->left = 0;
		return le;
	}

	Node<T> *parent, *child;
	parent = left;
	child = left->right;
	while (child->right != 0) {
		parent = child;
		child = child->right;
	}
	parent->right = child->left;
	child->left = 0;
	return child;
}



template <class T>
void Node<T>::inorder(std::stringstream &aux) const {
	if (left != 0) {
		left->inorder(aux);
	}
	if (aux.tellp() != 1) {
		aux << " ";
	}
	aux << value;
	if (right != 0) {
		right->inorder(aux);
	}
}

template <class T>
void Node<T>::print_tree(std::stringstream &aux) const {
	if (parent != 0){
		aux << "\n node " << value;
		aux << " parent " << parent->value;
	}else
		aux << "\n root " << value;
	if (left != 0)
		aux << " left " << left->value;
	if (right != 0)
		aux << " right " << right->value;
	aux << "\n";

	if (left != 0) {
		left->print_tree(aux);
	}
	if (right != 0) {
		right->print_tree(aux);
	}
}

template <class T>
void Node<T>::preorder(std::stringstream &aux) const {
	aux << value;
	if (left != 0) {
		aux << " ";
		left->preorder(aux);
	}
	if (right != 0) {
		aux << " ";
		right->preorder(aux);
	}
}

template <class T>
class SplayTree {
private:
	Node<T> *root;

public:
	SplayTree();
	~SplayTree();
	bool empty() const;
	void add(T);
	bool find(T);
	void remove(T);
	void removeAll();
	std::string inorder() const;
	std::string print_tree() const;
	std::string preorder() const;
};

template <class T>
SplayTree<T>::SplayTree() : root(0) {}

template <class T>
SplayTree<T>::~SplayTree() {
	removeAll();
}

template <class T>
bool SplayTree<T>::empty() const {
	return (root == 0);
}

template<class T>
void SplayTree<T>::add(T val) {

	if (root != 0) {
			Node<T>* added = root->add(val);
			root = root->splay(root,added);
	} else {
		root = new Node<T>(val);
	}
}
template <class T>
void SplayTree<T>::remove(T val) {
	if (root != 0) {
		if (val == root->value) {
			Node<T> *succ = 0;
			if (root->right != 0) {
				succ = root->succesor();
			} else if (root->left != 0) {
				succ = root->predecesor();
			}

			if (succ != 0) {
				succ->left = root->left;
				succ->right = root->right;
				succ->parent = 0;
				if (succ->left)
					succ->left->parent = succ;
				if (succ->right)
					succ->right->parent = succ;
			}
			delete root;
			root = succ;
		} else {
			Node<T>* p = root->remove(val);
			if (p != 0) {
				root = root->splay(root, p);
			}
		}
	}
}
template <class T>
void SplayTree<T>::removeAll() {
	if (root != 0) {
		root->removeChilds();
	}
	delete root;
	root = 0;
}

template <class T>
bool SplayTree<T>::find(T val){
	if (root != 0) {
		Node<T>* found = root->find(val);
		root = root->splay(root,found);
		return (root->value == val);
	} else {
		return false;
	}
}

template <class T>
std::string SplayTree<T>::inorder() const {
	std::stringstream aux;

	aux << "[";
	if (!empty()) {
		root->inorder(aux);
	}
	aux << "]";
	return aux.str();
}

template <class T>
std::string SplayTree<T>::print_tree() const {
	std::stringstream aux;

	aux << "\n ================================ ";
	if (!empty()) {
		root->print_tree(aux);
	}
	aux << " ================================ \n";
	return aux.str();
}



template <class T>
std::string SplayTree<T>::preorder() const {
	std::stringstream aux;

	aux << "[";
	if (!empty()) {
		root->preorder(aux);
	}
	aux << "]";
	return aux.str();
}

#endif /* SplayTree_H_ */
