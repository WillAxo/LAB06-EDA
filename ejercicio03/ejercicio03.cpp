#include <iostream>

using namespace std;

// Clase Nodo
class Nodo {
public:
    int data;
    Nodo* left;
    Nodo* right;

    // Constructor
    Nodo(int x) {
        data = x;
        left = nullptr;
        right = nullptr;
    }
};

// Clase Árbol Binario de Búsqueda
class ArbolBinarioBusqueda {
private:
    Nodo* root;

    // Función auxiliar para insertar
    Nodo* insertar(Nodo* node, int data) {
        if (node == nullptr) return new Nodo(data);
        if (data < node->data)
            node->left = insertar(node->left, data);
        else if (data > node->data)
            node->right = insertar(node->right, data);
        return node;
    }

public:
    ArbolBinarioBusqueda() {
        root = nullptr;
    }

    void insertar(int data) {
        root = insertar(root, data);
    }

    // Método iterativo para buscar un valor
    bool buscarIterativo(int key) {
        Nodo* current = root;
        while (current != nullptr) {
            if (key == current->data)
                return true;
            if (key < current->data)
                current = current->left;
            else
                current = current->right;
        }
        return false;
    }
};

int main() {
    ArbolBinarioBusqueda abb;
    abb.insertar(50);
    abb.insertar(30);
    abb.insertar(20);
    abb.insertar(40);
    abb.insertar(70);
    abb.insertar(60);
    abb.insertar(80);

    int x = 60;
    if (abb.buscarIterativo(x))
        cout << "El valor " << x << " existe en el arbol." << endl;
    else
        cout << "El valor " << x << " NO existe en el arbol." << endl;

    return 0;
}