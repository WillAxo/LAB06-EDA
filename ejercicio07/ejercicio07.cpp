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
    Nodo(int k) {
        key = k;
        left = nullptr;
        right = nullptr;
        height = 1;
    }
};

// Clase AVL
class AVLTree {
private:
    Nodo* root;

    int max(int a, int b) {
        return (a > b) ? a : b;
    }

    int height(Nodo* n) {
        if (n == nullptr) return 0;
        return n->height;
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

    Nodo* minValueNode(Nodo* node) {
        Nodo* current = node;
        while (current->left != nullptr)
            current = current->left;
        return current;
    }

    Nodo* insert(Nodo* node, int key) {
        if (node == nullptr) return (new Nodo(key));

        if (key < node->key)
            node->left = insert(node->left, key);
        else if (key > node->key)
            node->right = insert(node->right, key);
        else
            return node;

        node->height = 1 + max(height(node->left), height(node->right));
        int balance = getBalance(node);

        if (balance > 1 && key < node->left->key)
            return rightRotate(node);

        if (balance < -1 && key > node->right->key)
            return leftRotate(node);

        if (balance > 1 && key > node->left->key) {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        if (balance < -1 && key < node->right->key) {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    Nodo* deleteNode(Nodo* root, int key) {
        if (root == nullptr) return root;

        if (key < root->key)
            root->left = deleteNode(root->left, key);
        else if (key > root->key)
            root->right = deleteNode(root->right, key);
        else {
            if ((root->left == nullptr) || (root->right == nullptr)) {
                Nodo* temp = root->left ? root->left : root->right;

                if (temp == nullptr) {
                    temp = root;
                    root = nullptr;
                } else
                    *root = *temp;
                delete temp;
            } else {
                Nodo* temp = minValueNode(root->right);
                root->key = temp->key;
                root->right = deleteNode(root->right, temp->key);
            }
        }

        if (root == nullptr) return root;

        root->height = 1 + max(height(root->left), height(root->right));
        int balance = getBalance(root);

        if (balance > 1 && getBalance(root->left) >= 0)
            return rightRotate(root);

        if (balance > 1 && getBalance(root->left) < 0) {
            root->left = leftRotate(root->left);
            return rightRotate(root);
        }

        if (balance < -1 && getBalance(root->right) <= 0)
            return leftRotate(root);

        if (balance < -1 && getBalance(root->right) > 0) {
            root->right = rightRotate(root->right);
            return leftRotate(root);
        }

        return root;
    }

    void preOrder(Nodo* root) {
        if (root != nullptr) {
            cout << root->key << " ";
            preOrder(root->left);
            preOrder(root->right);
        }
    }

public:
    AVLTree() {
        root = nullptr;
    }

    void insertar(int key) {
        root = insert(root, key);
    }

    void eliminar(int key) {
        root = deleteNode(root, key);
    }

    void imprimirPreOrder() {
        preOrder(root);
        cout << endl;
    }
};

int main() {
    AVLTree tree;

    tree.insertar(9);
    tree.insertar(5);
    tree.insertar(10);
    tree.insertar(0);
    tree.insertar(6);
    tree.insertar(11);
    tree.insertar(-1);
    tree.insertar(12);
    tree.insertar(2);

    cout << "Recorrido PreOrder original:" << endl;
    tree.imprimirPreOrder();

    tree.eliminar(10);

    cout << "Recorrido PreOrder despues de eliminar 10:" << endl;
    tree.imprimirPreOrder();
    return 0;
}