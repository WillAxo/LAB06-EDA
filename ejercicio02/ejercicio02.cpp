#include <iostream>

using namespace std;

// Clase Nodo
class Nodo {
public:
    int key;
    Nodo* left;
    Nodo* right;

    // Constructor
    Nodo(int item) {
        key = item;
        left = nullptr;
        right = nullptr;
    }
};

// Clase Árbol Binario de Búsqueda
class ArbolBinarioBusqueda {
private:
    Nodo* root;

    // Función auxiliar para recorrido inorden
    void inorderRec(Nodo* root) {
        if (root != nullptr) {
            inorderRec(root->left);
            cout << root->key << " ";
            inorderRec(root->right);
        }
    }

public:
    // Constructor
    ArbolBinarioBusqueda() {
        root = nullptr;
    }

    // Método iterativo para insertar un nodo
    void insertarIterativo(int key) {
        Nodo* nuevoNodo = new Nodo(key);

        if (root == nullptr) {
            root = nuevoNodo;
            return;
        }

        Nodo* current = root;
        Nodo* parent = nullptr;

        while (current != nullptr) {
            parent = current;
            if (key < current->key)
                current = current->left;
            else if (key > current->key)
                current = current->right;
            else {
                // El valor ya existe, no se inserta duplicado
                delete nuevoNodo;
                return;
            }
        }

        if (key < parent->key)
            parent->left = nuevoNodo;
        else
            parent->right = nuevoNodo;
    }

    void imprimirInorden() {
        inorderRec(root);
        cout << endl;
    }
};

int main() {
    ArbolBinarioBusqueda abb;

    /* Estructura deseada:
            50
           /  \
          30   70
         / \   / \
        20 40 60 80
    */
    abb.insertarIterativo(50);
    abb.insertarIterativo(30);
    abb.insertarIterativo(20);
    abb.insertarIterativo(40);
    abb.insertarIterativo(70);
    abb.insertarIterativo(60);
    abb.insertarIterativo(80);

    cout << "Recorrido en orden del BST:" << endl;
    abb.imprimirInorden();

    return 0;
}