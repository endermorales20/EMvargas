#include <iostream>
#include <climits>

using namespace std;

struct Nodo {
    int dato;
    Nodo* izq;
    Nodo* der;
    Nodo* padre;

    Nodo(int valor, Nodo* p = nullptr) {
        dato = valor;
        izq = nullptr;
        der = nullptr;
        padre = p;
    }
};

struct NodoBST {
    int dato;
    NodoBST* izq;
    NodoBST* der;

    NodoBST(int valor) {
        dato = valor;
        izq = nullptr;
        der = nullptr;
    }
};


struct NodoCola {
    void* elemento;
    NodoCola* siguiente;

    NodoCola(void* elem) {
        elemento = elem;
        siguiente = nullptr;
    }
};

class ColaDinamica {
private:
    NodoCola* frente;
    NodoCola* final;
    int cant;

public:
    ColaDinamica() : frente(nullptr), final(nullptr), cant(0) {}

    ~ColaDinamica() {
        while (!estaVacia()) {
            desencolar();
        }
    }

    bool estaVacia() const {
        return frente == nullptr;
    }

    int tamano() const {
        return cant;
    }

    void encolar(void* elem) {
        NodoCola* nuevo = new NodoCola(elem);
        if (estaVacia()) {
            frente = nuevo;
            final = nuevo;
        } else {
            final->siguiente = nuevo;
            final = nuevo;
        }
        cant++;
    }

    void* desencolar() {
        if (estaVacia()) return nullptr;

        NodoCola* temp = frente;
        void* elem = temp->elemento;
        frente = frente->siguiente;

        if (frente == nullptr) {
            final = nullptr;
        }

        delete temp;
        cant--;
        return elem;
    }
};

class ArbolBalanceado {
private:
    NodoBST* raiz;

    void ordenarArreglo(int* arr, int n) {
        for (int i = 0; i < n - 1; i++) {
            for (int j = 0; j < n - 1 - i; j++) {
                if (arr[j] > arr[j + 1]) {
                    int temp = arr[j];
                    arr[j] = arr[j + 1];
                    arr[j + 1] = temp;
                }
            }
        }
    }

    NodoBST* construirBalanceado(int* valores, int inicio, int fin) {
        if (inicio > fin) return nullptr;

        int medio = inicio + (fin - inicio) / 2;
        NodoBST* nodo = new NodoBST(valores[medio]);

        nodo->izq = construirBalanceado(valores, inicio, medio - 1);
        nodo->der = construirBalanceado(valores, medio + 1, fin);

        return nodo;
    }

    void inorden(NodoBST* actual) {
        if (actual == nullptr) return;
        inorden(actual->izq);
        cout << actual->dato << " ";
        inorden(actual->der);
    }

    void liberar(NodoBST* actual) {
        if (actual == nullptr) return;
        liberar(actual->izq);
        liberar(actual->der);
        delete actual;
    }

public:
    ArbolBalanceado() : raiz(nullptr) {}

    ~ArbolBalanceado() {
        liberar(raiz);
    }

    void construirDesdeNodos(int* nodosRama, int cantidad) {
        liberar(raiz);
        raiz = nullptr;
        if (nodosRama == nullptr || cantidad <= 0) return;

        int* copia = new int[cantidad];
        for (int i = 0; i < cantidad; i++) {
            copia[i] = nodosRama[i];
        }

        ordenarArreglo(copia, cantidad);
        raiz = construirBalanceado(copia, 0, cantidad - 1);

        delete[] copia;
    }

    void mostrarInorden() {
        if (raiz == nullptr) {
            cout << "Arbol balanceado vacio." << endl;
            return;
        }
        cout << "Inorden (ordenado): ";
        inorden(raiz);
        cout << endl;
    }

    void mostrarPorNiveles() {
        if (raiz == nullptr) {
            cout << "Arbol balanceado vacio." << endl;
            return;
        }

        ColaDinamica cola;
        cola.encolar(raiz);
        int nivel = 0;

        while (!cola.estaVacia()) {
            int tam = cola.tamano();
            cout << "Nivel " << nivel << ": ";
            for (int i = 0; i < tam; i++) {
                NodoBST* actual = static_cast<NodoBST*>(cola.desencolar());
                cout << actual->dato << " ";
                if (actual->izq != nullptr) cola.encolar(actual->izq);
                if (actual->der != nullptr) cola.encolar(actual->der);
            }
            cout << endl;
            nivel++;
        }
    }
};

class ArbolMaxDinamico {
private:
    Nodo* raiz;

    void subir(Nodo* actual) {
        while (actual != nullptr && actual->padre != nullptr && actual->dato > actual->padre->dato) {
            int temp = actual->dato;
            actual->dato = actual->padre->dato;
            actual->padre->dato = temp;
            actual = actual->padre;
        }
    }

    void bajar(Nodo* actual) {
        while (actual != nullptr) {
            Nodo* mayor = actual;
            if (actual->izq != nullptr && actual->izq->dato > mayor->dato) mayor = actual->izq;
            if (actual->der != nullptr && actual->der->dato > mayor->dato) mayor = actual->der;

            if (mayor != actual) {
                int temp = actual->dato;
                actual->dato = mayor->dato;
                mayor->dato = temp;
                actual = mayor;
            } else {
                break;
            }
        }
    }

    Nodo* buscarPosicionInsercion() {
        if (raiz == nullptr) return nullptr;
        ColaDinamica cola;
        cola.encolar(raiz);

        while (!cola.estaVacia()) {
            Nodo* actual = static_cast<Nodo*>(cola.desencolar());
            if (actual->izq == nullptr || actual->der == nullptr) return actual;
            cola.encolar(actual->izq);
            cola.encolar(actual->der);
        }
        return nullptr;
    }

    Nodo* buscarUltimoNodo() {
        if (raiz == nullptr) return nullptr;
        ColaDinamica cola;
        cola.encolar(raiz);
        Nodo* ultimo = nullptr;

        while (!cola.estaVacia()) {
            ultimo = static_cast<Nodo*>(cola.desencolar());
            if (ultimo->izq != nullptr) cola.encolar(ultimo->izq);
            if (ultimo->der != nullptr) cola.encolar(ultimo->der);
        }
        return ultimo;
    }

    Nodo* buscarNodo(int valor) {
        if (raiz == nullptr) return nullptr;
        ColaDinamica cola;
        cola.encolar(raiz);

        while (!cola.estaVacia()) {
            Nodo* actual = static_cast<Nodo*>(cola.desencolar());
            if (actual->dato == valor) return actual;
            if (actual->izq != nullptr) cola.encolar(actual->izq);
            if (actual->der != nullptr) cola.encolar(actual->der);
        }
        return nullptr;
    }

    void desconectarUltimoNodo(Nodo* ultimo) {
        if (ultimo == nullptr) return;
        if (ultimo->padre == nullptr) {
            raiz = nullptr;
        } else if (ultimo->padre->der == ultimo) {
            ultimo->padre->der = nullptr;
        } else if (ultimo->padre->izq == ultimo) {
            ultimo->padre->izq = nullptr;
        }
        delete ultimo;
    }

    void ramaMenorSumaRec(Nodo* actual, int sumaActual, int* caminoActual, int profundidad,
                          int& menorSuma, int* mejorRama, int& tamMejorRama) {
        if (actual == nullptr) return;

        caminoActual[profundidad] = actual->dato;
        sumaActual += actual->dato;
        profundidad++;

        if (actual->izq == nullptr && actual->der == nullptr) {
            if (sumaActual < menorSuma) {
                menorSuma = sumaActual;
                tamMejorRama = profundidad;
                for (int i = 0; i < profundidad; i++) {
                    mejorRama[i] = caminoActual[i];
                }
            }
        } else {
            ramaMenorSumaRec(actual->izq, sumaActual, caminoActual, profundidad, menorSuma, mejorRama, tamMejorRama);
            ramaMenorSumaRec(actual->der, sumaActual, caminoActual, profundidad, menorSuma, mejorRama, tamMejorRama);
        }
    }

    void liberarMemoria(Nodo* actual) {
        if (actual == nullptr) return;
        liberarMemoria(actual->izq);
        liberarMemoria(actual->der);
        delete actual;
    }

public:
    ArbolMaxDinamico() : raiz(nullptr) {}

    ~ArbolMaxDinamico() {
        liberarMemoria(raiz);
    }

    void insertar(int valor) {
        if (raiz == nullptr) {
            raiz = new Nodo(valor);
            return;
        }

        Nodo* padreDestino = buscarPosicionInsercion();
        Nodo* nuevo = new Nodo(valor, padreDestino);

        if (padreDestino->izq == nullptr) {
            padreDestino->izq = nuevo;
        } else {
            padreDestino->der = nuevo;
        }

        subir(nuevo);
    }

    bool eliminar(int valor) {
        Nodo* objetivo = buscarNodo(valor);
        if (objetivo == nullptr) return false;

        Nodo* ultimo = buscarUltimoNodo();
        if (objetivo == ultimo) {
            desconectarUltimoNodo(ultimo);
            return true;
        }

        objetivo->dato = ultimo->dato;
        desconectarUltimoNodo(ultimo);

        if (objetivo->padre != nullptr && objetivo->dato > objetivo->padre->dato) {
            subir(objetivo);
        } else {
            bajar(objetivo);
        }
        return true;
    }

    int* obtenerRamaMenorSuma(int& sumaResultante, int& cantidadNodos) {
        const int MAX_ALTURA = 1000;
        int* caminoActual = new int[MAX_ALTURA];
        int* mejorRama = new int[MAX_ALTURA];
        int menorSuma = INT_MAX;
        cantidadNodos = 0;

        if (raiz == nullptr) {
            delete[] caminoActual;
            delete[] mejorRama;
            sumaResultante = 0;
            return nullptr;
        }

        ramaMenorSumaRec(raiz, 0, caminoActual, 0, menorSuma, mejorRama, cantidadNodos);
        sumaResultante = menorSuma;

        delete[] caminoActual;
        return mejorRama;
    }

    void mostrarPorNiveles() {
        if (raiz == nullptr) {
            cout << "Arbol vacio." << endl;
            return;
        }

        ColaDinamica cola;
        cola.encolar(raiz);
        int nivel = 0;

        while (!cola.estaVacia()) {
            int tamNivel = cola.tamano();
            cout << "Nivel " << nivel << ": ";
            for (int i = 0; i < tamNivel; i++) {
                Nodo* actual = static_cast<Nodo*>(cola.desencolar());
                cout << actual->dato << " ";
                if (actual->izq != nullptr) cola.encolar(actual->izq);
                if (actual->der != nullptr) cola.encolar(actual->der);
            }
            cout << endl;
            nivel++;
        }
    }
};

int main() {
    ArbolMaxDinamico arbolMax;
    arbolMax.insertar(15);
    arbolMax.insertar(40);
    arbolMax.insertar(25);
    arbolMax.insertar(60);
    arbolMax.insertar(10);

    cout << "=== Arbol de maximos por niveles ===" << endl;
    arbolMax.mostrarPorNiveles();

    int menorSuma = 0;
    int cantidadNodos = 0;
    int* rama = arbolMax.obtenerRamaMenorSuma(menorSuma, cantidadNodos);

    cout << "\nRama con menor suma (" << menorSuma << "): ";
    for (int i = 0; i < cantidadNodos; i++) {
        cout << rama[i] << " ";
    }
    cout << endl;

    ArbolBalanceado arbolBalanceado;
    arbolBalanceado.construirDesdeNodos(rama, cantidadNodos);

    cout << "\n=== Nuevo arbol binario balanceado ===" << endl;
    arbolBalanceado.mostrarPorNiveles();
    arbolBalanceado.mostrarInorden();

    delete[] rama;
    return 0;
}