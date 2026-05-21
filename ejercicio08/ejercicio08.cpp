#include <iostream>

using namespace std;

// Clase Árbol Red-Black
class RedBlackTree {

private:

    // Clase Nodo
    class Nodo {
    public:
        int data;
        char colour; // 'R' = Rojo, 'B' = Negro

        Nodo* left;
        Nodo* right;
        Nodo* parent;

        // Constructor
        Nodo(int data) {
            this->data = data;
            left = nullptr;
            right = nullptr;
            parent = nullptr;
            this->colour = 'R'; // Los nuevos nodos siempre nacen rojos
        }
    };

    Nodo* root;

    // Rotación izquierda
    void leftRotate(Nodo* x) {
        Nodo* y = x->right;
        x->right = y->left;
        if (y->left != nullptr)
            y->left->parent = x;
        y->parent = x->parent;
        if (x->parent == nullptr)
            root = y;
        else if (x == x->parent->left)
            x->parent->left = y;
        else
            x->parent->right = y;
        y->left = x;
        x->parent = y;
    }

    // Rotación derecha
    void rightRotate(Nodo* x) {
        Nodo* y = x->left;
        x->left = y->right;
        if (y->right != nullptr)
            y->right->parent = x;
        y->parent = x->parent;
        if (x->parent == nullptr)
            root = y;
        else if (x == x->parent->left)
            x->parent->left = y;
        else
            x->parent->right = y;
        y->right = x;
        x->parent = y;
    }

    // Corregir infracciones del árbol Rojo-Negro después de insertar
    void fixViolation(Nodo*& ptr) {
        Nodo* parent_ptr = nullptr;
        Nodo* grand_parent_ptr = nullptr;

        while ((ptr != root) && (ptr->colour != 'B') && (ptr->parent->colour == 'R')) {
            parent_ptr = ptr->parent;
            grand_parent_ptr = ptr->parent->parent;

            // Caso A: El padre del nodo es el hijo izquierdo del abuelo
            if (parent_ptr == grand_parent_ptr->left) {
                Nodo* uncle_ptr = grand_parent_ptr->right;

                // Caso 1: El tío es rojo (Solo recoloración)
                if (uncle_ptr != nullptr && uncle_ptr->colour == 'R') {
                    grand_parent_ptr->colour = 'R';
                    parent_ptr->colour = 'B';
                    uncle_ptr->colour = 'B';
                    ptr = grand_parent_ptr;
                } else {
                    // Caso 2: El nodo es hijo derecho del padre (Rotación Izquierda)
                    if (ptr == parent_ptr->right) {
                        leftRotate(parent_ptr);
                        ptr = parent_ptr;
                        parent_ptr = ptr->parent;
                    }
                    // Caso 3: El nodo es hijo izquierdo del padre (Rotación Derecha)
                    rightRotate(grand_parent_ptr);
                    swap(parent_ptr->colour, grand_parent_ptr->colour);
                    ptr = parent_ptr;
                }
            }
            // Caso B: El padre del nodo es el hijo derecho del abuelo
            else {
                Nodo* uncle_ptr = grand_parent_ptr->left;

                // Caso 1: El tío es rojo (Recoloración)
                if ((uncle_ptr != nullptr) && (uncle_ptr->colour == 'R')) {
                    grand_parent_ptr->colour = 'R';
                    parent_ptr->colour = 'B';
                    uncle_ptr->colour = 'B';
                    ptr = grand_parent_ptr;
                } else {
                    // Caso 2: El nodo es hijo izquierdo del padre (Rotación Derecha)
                    if (ptr == parent_ptr->left) {
                        rightRotate(parent_ptr);
                        ptr = parent_ptr;
                        parent_ptr = ptr->parent;
                    }
                    // Caso 3: El nodo es hijo derecho del padre (Rotación Izquierda)
                    leftRotate(grand_parent_ptr);
                    swap(parent_ptr->colour, grand_parent_ptr->colour);
                    ptr = parent_ptr;
                }
            }
        }
        root->colour = 'B'; // La raíz siempre debe ser negra
    }

    void printHelper(Nodo* root, string indent, bool last) {
        if (root != nullptr) {
            cout << indent;
            if (last) {
                cout << "R----";
                indent += "   ";
            } else {
                cout << "L----";
                indent += "|  ";
            }
            cout << root->data << "(" << root->colour << ")" << endl;
            printHelper(root->left, indent, false);
            printHelper(root->right, indent, true);
        }
    }

public:
    RedBlackTree() {
        root = nullptr;
    }

    void insert(const int& data) {
        Nodo* nuevo = new Nodo(data);

        if (root == nullptr) {
            nuevo->colour = 'B';
            root = nuevo;
            return;
        }

        Nodo* parent = nullptr;
        Nodo* current = root;

        while (current != nullptr) {
            parent = current;
            if (nuevo->data < current->data)
                current = current->left;
            else
                current = current->right;
        }

        nuevo->parent = parent;
        if (nuevo->data < parent->data)
            parent->left = nuevo;
        else
            parent->right = nuevo;

        fixViolation(nuevo);
    }

    void printTree() {
        if (root)
            printHelper(root, "", true);
    }
};

int main() {
    RedBlackTree tree;

    tree.insert(7);
    tree.insert(3);
    tree.insert(18);
    tree.insert(10);
    tree.insert(22);
    tree.insert(8);
    tree.insert(11);
    tree.insert(26);

    cout << "Arbol Red-Black final:" << endl;
    tree.printTree();

    return 0;
}