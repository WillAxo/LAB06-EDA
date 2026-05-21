#include <iostream>

using namespace std;

// Clase Nodo
class Nodo {
public:
    int key;
    Nodo* left;
    Nodo* right;

    // Constructor
    Nodo(int valor) {
        key = valor;
        left = nullptr;
        right = nullptr;
    }
};

// Clase Árbol Binario de Búsqueda
class ArbolBinarioBusqueda {
private:
    Nodo* root;

    Nodo* insertar(Nodo* root, int key) {
        if (root == nullptr) return new Nodo(key);
        if (key < root->key)
            root->left = insertar(root->left, key);
        else if (key > root->key)
            root->right = insertar(root->right, key);
        return root;
    }

    void inorder(Nodo* root) {
        if (root != nullptr) {
            inorder(root->left);
            cout << root->key << " ";
            inorder(root->right);
        }
    }

    // Encontrar el valor mínimo sucesor (el más a la izquierda del subárbol derecho)
    Nodo* minValueNode(Nodo* node) {
        Nodo* current = node;
        while (current && current->left != nullptr)
            current = current->left;
        return current;
    }

    // Función recursiva de eliminación
    Nodo* deleteNode(Nodo* root, int key) {
        if (root == nullptr) return root;

        if (key < root->key)
            root->left = deleteNode(root->left, key);
        else if (key > root->key)
            root->right = deleteNode(root->right, key);
        else {
            // Nodo con un solo hijo o sin hijos
            if (root->left == nullptr) {
                Nodo* temp = root->right;
                delete root;
                return temp;
            } else if (root->right == nullptr) {
                Nodo* temp = root->left;
                delete root;
                return temp;
            }

            // Nodo con dos hijos: obtener el sucesor inorden
            Nodo* temp = minValueNode(root->right);
            root->key = temp->key;
            root->right = deleteNode(root->right, temp->key);
        }
        return root;
    }

public:
    ArbolBinarioBusqueda() {
        root = nullptr;
    }

    void insertar(int key) {
        root = insertar(root, key);
    }

    void eliminar(int key) {
        root = deleteNode(root, key);
    }

    void imprimirInorden() {
        inorder(root);
        cout << endl;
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

    cout << "Arbol original:" << endl;
    abb.imprimirInorden();

    cout << "Eliminando el elemento 20..." << endl;
    abb.eliminar(20);
    abb.imprimirInorden();

    cout << "Eliminando el elemento 30..." << endl;
    abb.eliminar(30);
    abb.imprimirInorden();

    cout << "Eliminando el elemento 50 (raiz)..." << endl;
    abb.eliminar(50);

    cout << "Arbol despues de eliminar:" << endl;
    abb.imprimirInorden();

    return 0;
}