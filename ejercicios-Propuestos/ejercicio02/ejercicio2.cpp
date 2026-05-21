#include <iostream>

using namespace std;

// Estructura del Nodo que compone el árbol enlazado de forma dinámica
struct NodoArbol {
    int dato;
    NodoArbol* izquierdo;
    NodoArbol* derecho;

    NodoArbol(int valor) {
        dato = valor;
        izquierdo = nullptr;
        derecho = nullptr;
    }
};

class BSTListaEnlazada {
private:
    NodoArbol* raiz;

    // Inserción recursiva mediante enlaces de memoria
    NodoArbol* insertarNodo(NodoArbol* actual, int valor) {
        if (actual == nullptr) {
            return new NodoArbol(valor);
        }

        if (valor < actual->dato) {
            actual->izquierdo = insertarNodo(actual->izquierdo, valor);
        } else if (valor > actual->dato) {
            actual->derecho = insertarNodo(actual->derecho, valor);
        }
        return actual;
    }

    // Recorrido Inorden para verificar que se guardaron correctamente
    void mostrarInorden(NodoArbol* actual) {
        if (actual == nullptr) return;
        mostrarInorden(actual->izquierdo);
        cout << actual->dato << " ";
        mostrarInorden(actual->derecho);
    }

public:
    BSTListaEnlazada() {
        raiz = nullptr;
    }

    void insertar(int valor) {
        raiz = insertarNodo(raiz, valor);
    }

    void imprimir() {
        cout << "Elementos del BST (Recorrido Inorden): ";
        mostrarInorden(raiz);
        cout << endl;
    }
};

int main() {
    BSTListaEnlazada bst;

    bst.insertar(45);
    bst.insertar(12);
    bst.insertar(78);
    bst.insertar(34);
    bst.insertar(65);
    bst.insertar(90);

    bst.imprimir();

    return 0;
}