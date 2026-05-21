#include <iostream>
#include <vector>

using namespace std;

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

class ArbolComparador {
private:
    Nodo* root;

    Nodo* insertar(Nodo* node, int val) {
        if (node == nullptr) return new Nodo(val);
        if (val < node->data)
            node->left = insertar(node->left, val);
        else if (val > node->data)
            node->right = insertar(node->right, val);
        return node;
    }

    // Guarda los elementos del recorrido Inorden dentro de un vector dinámico
    void guardarInorden(Nodo* node, vector<int>& elementos) {
        if (node == nullptr) return;
        guardarInorden(node->left, elementos);
        elementos.push_back(node->data);
        guardarInorden(node->right, elementos);
    }

public:
    ArbolComparador() {
        root = nullptr;
    }

    void insertar(int val) {
        root = insertar(root, val);
    }

    Nodo* getRoot() {
        return root;
    }

    // Función estática encargada de realizar la comparación de los dos vectores resultantes
    static bool tienenMismosElementos(ArbolComparador& arbol1, ArbolComparador& arbol2) {
        vector<int> elementosArbol1;
        vector<int> elementosArbol2;

        arbol1.guardarInorden(arbol1.getRoot(), elementosArbol1);
        arbol2.guardarInorden(arbol2.getRoot(), elementosArbol2);

        // Si no tienen la misma cantidad de elementos, es imposible que sean iguales
        if (elementosArbol1.size() != elementosArbol2.size()) {
            return false;
        }

        // Comparar elemento por elemento
        for (size_t i = 0; i < elementosArbol1.size(); i++) {
            if (elementosArbol1[i] != elementosArbol2[i]) {
                return false;
            }
        }
        return true;
    }
};

int main() {
    ArbolComparador arbolA;
    ArbolComparador arbolB;

    // Árbol A: Insertados en un orden específico
    arbolA.insertar(15);
    arbolA.insertar(10);
    arbolA.insertar(20);

    // Árbol B: Insertados en un orden distinto (diferente forma), pero mismos datos finales
    arbolB.insertar(10);
    arbolB.insertar(20);
    arbolB.insertar(15);

    cout << "--- Comparando Arbol A y Arbol B ---" << endl;
    if (ArbolComparador::tienenMismosElementos(arbolA, arbolB)) {
        cout << "Resultado: Ambos arboles contienen exactamente los mismos elementos." << endl;
    } else {
        cout << "Resultado: Los arboles tienen elementos diferentes." << endl;
    }

    // Agregar un elemento extra al Árbol B para romper la igualdad de prueba
    cout << "\nAgregando el valor 99 al Arbol B..." << endl;
    arbolB.insertar(99);

    if (ArbolComparador::tienenMismosElementos(arbolA, arbolB)) {
        cout << "Resultado: Ambos arboles contienen exactamente los mismos elementos." << endl;
    } else {
        cout << "Resultado: Los arboles YA NO tienen los mismos elementos." << endl;
    }

    return 0;
}