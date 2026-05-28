#include <iostream>

using namespace std;

// Clase Nodo
class Nodo {
public:
    int data;
    Nodo* left;
    Nodo* right;

    Nodo(int val) {
        data = val;
        left = nullptr;
        right = nullptr;
    }
};

// Clase Árbol Binario de Búsqueda
class ArbolBST {
private:
    Nodo* root;

    // Función auxiliar para insertar elementos
    Nodo* insertar(Nodo* node, int val) {
        if (node == nullptr) return new Nodo(val);
        if (val < node->data)
            node->left = insertar(node->left, val);
        else if (val > node->data)
            node->right = insertar(node->right, val);
        return node;
    }

    // Recorrido Inorden Inverso para encontrar el segundo elemento más grande
    // Usamos un contador por referencia para saber cuántos nodos hemos visitado
    void encontrarSegundoMasGrande(Nodo* node, int& contador, int& resultado) {
        // Caso base o si ya encontramos el segundo elemento
        if (node == nullptr || contador >= 2) return;

        // 1. Ir al subárbol derecho primero (valores más grandes)
        encontrarSegundoMasGrande(node->right, contador, resultado);

        // 2. Visitar la raíz actual
        contador++;
        if (contador == 2) {
            resultado = node->data;
            return;
        }

        // 3. Ir al subárbol izquierdo
        encontrarSegundoMasGrande(node->left, contador, resultado);
    }

public:
    ArbolBST() {
        root = nullptr;
    }

    void insertar(int val) {
        root = insertar(root, val);
    }

    void mostrarSegundoMasGrande() {
        int contador = 0;
        int resultado = -1;
        
        encontrarSegundoMasGrande(root, contador, resultado);
        
        if (contador < 2) {
            cout << "El arbol no tiene suficientes elementos para determinar el segundo mas grande." << endl;
        } else {
            cout << "El segundo valor mas grande del arbol es: " << resultado << endl;
        }
    }
};

int main() {
    ArbolBST abb;
    
    // Insertamos valores de prueba
    abb.insertar(50);
    abb.insertar(30);
    abb.insertar(70);
    abb.insertar(60);
    abb.insertar(80);
    abb.insertar(20);
    abb.insertar(40);

    // El más grande es 80, por lo tanto el segundo más grande debe ser 70
    abb.mostrarSegundoMasGrande();

    return 0;
}