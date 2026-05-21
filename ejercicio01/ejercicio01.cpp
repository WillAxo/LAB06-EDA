#include <iostream>

using namespace std;

class ArbolBinarioOrdenado {
private:

    // Clase Nodo
    class Nodo {
    public:
        int info;
        Nodo* izq;
        Nodo* der;

        Nodo(int valor) {
            info = valor;
            izq = nullptr;
            der = nullptr;
        }
    };

    Nodo* raiz;

    void borrar(Nodo* reco) {
        if (reco != nullptr) {
            borrar(reco->izq);
            borrar(reco->der);
            delete reco;
        }
    }

    void imprimirPre(Nodo* reco) {
        if (reco != nullptr) {
            cout << reco->info << " ";
            imprimirPre(reco->izq);
            imprimirPre(reco->der);
        }
    }

    void imprimirIn(Nodo* reco) {
        if (reco != nullptr) {
            imprimirIn(reco->izq);
            cout << reco->info << " ";
            imprimirIn(reco->der);
        }
    }

    void imprimirPost(Nodo* reco) {
        if (reco != nullptr) {
            imprimirPost(reco->izq);
            imprimirPost(reco->der);
            cout << reco->info << " ";
        }
    }

public:
    ArbolBinarioOrdenado() {
        raiz = nullptr;
    }

    ~ArbolBinarioOrdenado() {
        borrar(raiz);
    }

    void insertar(int info) {
        Nodo* nuevo = new Nodo(info);
        if (raiz == nullptr) {
            raiz = nuevo;
        } else {
            Nodo* anterior = nullptr;
            Nodo* reco = raiz;
            while (reco != nullptr) {
                anterior = reco;
                if (info < reco->info)
                    reco = reco->izq;
                else
                    reco = reco->der;
            }
            if (info < anterior->info)
                anterior->izq = nuevo;
            else
                anterior->der = nuevo;
        }
    }

    void imprimirPre() {
        imprimirPre(raiz);
        cout << "\n";
    }

    void imprimirIn() {
        imprimirIn(raiz);
        cout << "\n";
    }

    void imprimirPost() {
        imprimirPost(raiz);
        cout << "\n";
    }
};

int main() {
    ArbolBinarioOrdenado abo;
    abo.insertar(100);
    abo.insertar(50);
    abo.insertar(25);
    abo.insertar(75);
    abo.insertar(150);

    cout << "Impresion preorden: " << endl;
    abo.imprimirPre();

    cout << "Impresion inorden: " << endl;
    abo.imprimirIn();

    cout << "Impresion postorden: " << endl;
    abo.imprimirPost();

    return 0;
}