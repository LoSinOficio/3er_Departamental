#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <limits>

using namespace std;

class Arbol {
private:
    struct Nodo {
        int dato;
        Nodo* izq;
        Nodo* der;
        Nodo(int v) : dato(v), izq(0), der(0) {}
    };

    Nodo* raiz;

    Nodo* insertarRec(Nodo* act, int v, bool& ok) {
        if (!act) { ok = true; return new Nodo(v); }
        if (v < act->dato) act->izq = insertarRec(act->izq, v, ok);
        else if (v > act->dato) act->der = insertarRec(act->der, v, ok);
        else ok = false;
        return act;
    }

    bool buscarRec(Nodo* act, int v) const {
        if (!act) return false;
        if (v == act->dato) return true;
        return (v < act->dato) ? buscarRec(act->izq, v) : buscarRec(act->der, v);
    }

    Nodo* minNodo(Nodo* act) const {
        while (act && act->izq) act = act->izq;
        return act;
    }

    Nodo* eliminarRec(Nodo* act, int v, bool& ok) {
        if (!act) return 0;
        if (v < act->dato) act->izq = eliminarRec(act->izq, v, ok);
        else if (v > act->dato) act->der = eliminarRec(act->der, v, ok);
        else {
            ok = true;
            if (!act->izq) { Nodo* tmp = act->der; delete act; return tmp; }
            if (!act->der) { Nodo* tmp = act->izq; delete act; return tmp; }
            Nodo* suc = minNodo(act->der);
            act->dato = suc->dato;
            act->der = eliminarRec(act->der, suc->dato, ok);
        }
        return act;
    }

    void inorden(Nodo* act) const {
        if (!act) return;
        inorden(act->izq);
        cout << act->dato << " ";
        inorden(act->der);
    }

    void preorden(Nodo* act) const {
        if (!act) return;
        cout << act->dato << " ";
        preorden(act->izq);
        preorden(act->der);
    }

    void postorden(Nodo* act) const {
        if (!act) return;
        postorden(act->izq);
        postorden(act->der);
        cout << act->dato << " ";
    }

    void preordenJson(Nodo* act, vector<int>& vals) const {
        if (!act) return;
        vals.push_back(act->dato);
        preordenJson(act->izq, vals);
        preordenJson(act->der, vals);
    }

    void liberar(Nodo* act) {
        if (!act) return;
        liberar(act->izq);
        liberar(act->der);
        delete act;
    }

public:
    Arbol() : raiz(0) {}
    ~Arbol() { liberar(raiz); }

    bool insertar(int v) {
        bool ok = false;
        raiz = insertarRec(raiz, v, ok);
        return ok;
    }

    bool buscar(int v) const { return buscarRec(raiz, v); }

    bool eliminar(int v) {
        bool ok = false;
        raiz = eliminarRec(raiz, v, ok);
        return ok;
    }

    void mostrarRecorridos() const {
        cout << "\nInorden:   "; inorden(raiz);
        cout << "\nPreorden:  "; preorden(raiz);
        cout << "\nPostorden: "; postorden(raiz);
        cout << "\n";
    }

    void guardarJson(const string& archivo) const {
        vector<int> vals;
        preordenJson(raiz, vals);
        ofstream out(archivo.c_str());
        out << "{\"nodos\":[";
        for (size_t i = 0; i < vals.size(); ++i) out << (i ? "," : "") << vals[i];
        out << "]}\n";
    }

    void cargarJson(const string& archivo) {
        ifstream in(archivo.c_str());
        if (!in) { cout << "No se pudo abrir.\n"; return; }
        liberar(raiz); raiz = 0;
        string txt((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
        size_t p = txt.find('['), fin = txt.find(']');
        if (p == string::npos || fin == string::npos) return;
        stringstream ss(txt.substr(p + 1, fin - p - 1));
        string item;
        while (getline(ss, item, ',')) {
            if (!item.empty()) insertar(atoi(item.c_str()));
        }
    }
};

class Aplicacion {
    Arbol arbol;

    int leerInt(const string& msg) const {
        int x;
        while (cout << msg && !(cin >> x)) {
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return x;
    }

    string leerStr(const string& msg) const {
        string s; cout << msg; getline(cin, s); return s;
    }

public:
    void ejecutar() {
        int n = leerInt("Cantidad inicial de valores: ");
        for (int i = 0; i < n; ++i) {
            int v = leerInt("Valor: ");
            if (!arbol.insertar(v)) cout << "El valor ya existe.\n";
        }

        int op;
        do {
            cout << "\n===== PRACTICA 7 - ARBOL BINARIO =====\n"
                 << "1. Insertar nodo\n"
                 << "2. Buscar nodo\n"
                 << "3. Eliminar nodo\n"
                 << "4. Mostrar recorridos (In/Pre/Post)\n"
                 << "5. Guardar en JSON\n"
                 << "6. Cargar desde JSON\n"
                 << "0. Salir\n";
            op = leerInt("Opcion: ");

            if (op == 1) {
                cout << (arbol.insertar(leerInt("Valor: ")) ? "Insertado.\n" : "Ya existe.\n");
            } else if (op == 2) {
                cout << (arbol.buscar(leerInt("Valor a buscar: ")) ? "Encontrado.\n" : "No existe.\n");
            } else if (op == 3) {
                cout << (arbol.eliminar(leerInt("Valor a eliminar: ")) ? "Eliminado.\n" : "No encontrado.\n");
            } else if (op == 4) {
                arbol.mostrarRecorridos();
            } else if (op == 5) {
                arbol.guardarJson(leerStr("Archivo JSON: "));
                cout << "Guardado.\n";
            } else if (op == 6) {
                arbol.cargarJson(leerStr("Archivo JSON: "));
                cout << "Cargado.\n";
            }
        } while (op != 0);
    }
};

int main() {
    Aplicacion app;
    app.ejecutar();
    return 0;
}