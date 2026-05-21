#include <iostream>

using namespace std;

// Clase Nodo
class Nodo {
public:
    int key;
    int height;
    Nodo* left;
    Nodo* right;

    // Constructor
    Nodo(int valor) {
        key = valor;
        height = 1;
        left = nullptr;
        right = nullptr;
    }
};

// Clase AVL
class AVLTree {
private:
    Nodo* root;

    int height(Nodo* n) {
        if (n == nullptr) return 0;
        return n->height;
    }

    int max(int a, int b) {
        return (a > b) ? a : b;
    }

    Nodo* rightRotate(Nodo* y) {
        Nodo* x = y->left;
        Nodo* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;

        return x;
    }

    Nodo* leftRotate(Nodo* x) {
        Nodo* y = x->right;
        Nodo* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;

        return y;
    }

    int getBalance(Nodo* n) {
        if (n == nullptr) return 0;
        return height(n->left) - height(n->right);
    }

    Nodo* insert(Nodo* node, int key) {
        if (node == nullptr) return new Nodo(key);

        if (key < node->key)
            node->left = insert(node->left, key);
        else if (key > node->key)
            node->right = insert(node->right, key);
        else
            return node; // No permite duplicados

        node->height = 1 + max(height(node->left), height(node->right));

        int balance = getBalance(node);

        // Caso Izquierda Izquierda
        if (balance > 1 && key < node->left->key)
            return rightRotate(node);

        // Caso Derecha Derecha
        if (balance < -1 && key > node->right->key)
            return leftRotate(node);

        // Caso Izquierda Derecha
        if (balance > 1 && key > node->left->key) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // Caso Derecha Izquierda
        if (balance < -1 && key < node->right->key) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    void preOrder(Nodo* root) {
        if (root != nullptr) {
            cout << root->key << " ";
            preOrder(root->left);
            preOrder(root->right);
        }
    }

    void inOrder(Nodo* root) {
        if (root != nullptr) {
            inOrder(root->left);
            cout << root->key << " ";
            inOrder(root->right);
        }
    }

    void postOrder(Nodo* root) {
        if (root != nullptr) {
            postOrder(root->left);
            postOrder(root->right);
            cout << root->key << " ";
        }
    }

public:
    AVLTree() {
        root = nullptr;
    }

    void insertar(int key) {
        root = insert(root, key);
    }

    void imprimirPreOrder() {
        preOrder(root);
        cout << endl;
    }

    void imprimirInOrder() {
        inOrder(root);
        cout << endl;
    }

    void imprimirPostOrder() {
        postOrder(root);
        cout << endl;
    }
};

int main() {
    AVLTree tree;

    tree.insertar(10);
    tree.insertar(20);
    tree.insertar(30);
    tree.insertar(40);
    tree.insertar(50);
    tree.insertar(25);

    cout << "Recorrido PreOrder del arbol AVL:" << endl;
    tree.imprimirPreOrder();

    cout << "Recorrido InOrder del arbol AVL:" << endl;
    tree.imprimirInOrder();

    cout << "Recorrido PostOrder del arbol AVL:" << endl;
    tree.imprimirPostOrder();

    return 0;
}