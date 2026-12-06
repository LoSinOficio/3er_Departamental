#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <limits>
#include <cstdlib>

using namespace std;

class Arbol {
private:
    struct Nodo {
        int dato;
        Nodo* izq;
        Nodo* der;
        explicit Nodo(int v) : dato(v), izq(nullptr), der(nullptr) {}
    };

    Nodo* raiz = nullptr;

    Nodo* insRec(Nodo* act, int v, bool& ok) {
        if (!act) { ok = true; return new Nodo(v); }
        if (v < act->dato) act->izq = insRec(act->izq, v, ok);
        else if (v > act->dato) act->der = insRec(act->der, v, ok);
        else ok = false;
        return act;
    }

    bool busRec(Nodo* act, int v) const {
        if (!act) return false;
        if (v == act->dato) return true;
        return v < act->dato ? busRec(act->izq, v) : busRec(act->der, v);
    }

    Nodo* minNodo(Nodo* act) const {
        while (act && act->izq) act = act->izq;
        return act;
    }

    Nodo* elimRec(Nodo* act, int v, bool& ok) {
        if (!act) return nullptr;
        if (v < act->dato) act->izq = elimRec(act->izq, v, ok);
        else if (v > act->dato) act->der = elimRec(act->der, v, ok);
        else {
            ok = true;
            if (!act->izq) { Nodo* tmp = act->der; delete act; return tmp; }
            if (!act->der) { Nodo* tmp = act->izq; delete act; return tmp; }
            Nodo* suc = minNodo(act->der);
            act->dato = suc->dato;
            act->der = elimRec(act->der, suc->dato, ok);
        }
        return act;
    }

    void rec(Nodo* act, int tipo) const {
        if (!act) return;
        if (tipo == 2) cout << act->dato << " "; // Preorden
        rec(act->izq, tipo);
        if (tipo == 1) cout << act->dato << " "; // Inorden
        rec(act->der, tipo);
        if (tipo == 3) cout << act->dato << " "; // Postorden
    }

    void preJson(Nodo* act, vector<int>& vals) const {
        if (!act) return;
        vals.push_back(act->dato);
        preJson(act->izq, vals);
        preJson(act->der, vals);
    }

    void liberar(Nodo* act) {
        if (!act) return;
        liberar(act->izq);
        liberar(act->der);
        delete act;
    }

public:
    ~Arbol() { liberar(raiz); }

    bool insertar(int v) { bool ok = false; raiz = insRec(raiz, v, ok); return ok; }
    bool buscar(int v) const { return busRec(raiz, v); }
    bool eliminar(int v) { bool ok = false; raiz = elimRec(raiz, v, ok); return ok; }

    void mostrarRecorridos() const {
        cout << "\nInorden:   "; rec(raiz, 1);
        cout << "\nPreorden:  "; rec(raiz, 2);
        cout << "\nPostorden: "; rec(raiz, 3);
        cout << "\n";
    }

    bool guardarJson(const string& archivo) const {
        ofstream out(archivo.c_str());
        if (!out) return false;
        vector<int> vals;
        preJson(raiz, vals);
        out << "{\"nodos\":[";
        for (size_t i = 0; i < vals.size(); ++i) out << (i ? "," : "") << vals[i];
        out << "]}\n";
        return true;
    }

    bool cargarJson(const string& archivo) {
        ifstream in(archivo.c_str());
        if (!in) return false;
        liberar(raiz); raiz = nullptr;
        string txt((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
        size_t p = txt.find('['), fin = txt.find(']');
        if (p == string::npos || fin == string::npos) return false;
        stringstream ss(txt.substr(p + 1, fin - p - 1));
        string item;
        while (getline(ss, item, ',')) {
            if (!item.empty()) insertar(atoi(item.c_str()));
        }
        return true;
    }
};

class Aplicacion {
    Arbol arbol;

    int leerInt(const string& msg) const {
        int x;
        while (cout << msg && !(cin >> x)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "[ERROR] Ingresa un numero entero.\n";
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return x;
    }

    string leerStr(const string& msg) const {
        string s;
        cout << msg;
        getline(cin, s);
        return s;
    }

    void mostrarMenu() const {
        cout << "\n==============================================\n"
             << "       PRACTICA 7 - ARBOL BINARIO (BST)       \n"
             << "==============================================\n"
             << "  1. Insertar nodo\n"
             << "  2. Buscar nodo\n"
             << "  3. Eliminar nodo\n"
             << "  4. Mostrar recorridos (In / Pre / Post)\n"
             << "  5. Guardar en JSON\n"
             << "  6. Cargar desde JSON\n"
             << "  0. Salir\n"
             << "==============================================\n";
    }

public:
    void ejecutar() {
        int op;
        do {
            mostrarMenu();
            op = leerInt("Selecciona una opcion: ");
            switch (op) {
                case 1: cout << (arbol.insertar(leerInt("Valor: ")) ? "[OK] Insertado.\n" : "[AVISO] Ya existe.\n"); break;
                case 2: cout << (arbol.buscar(leerInt("Valor a buscar: ")) ? "[OK] Encontrado.\n" : "[AVISO] No existe.\n"); break;
                case 3: cout << (arbol.eliminar(leerInt("Valor a eliminar: ")) ? "[OK] Eliminado.\n" : "[AVISO] No encontrado.\n"); break;
                case 4: arbol.mostrarRecorridos(); break;
                case 5: cout << (arbol.guardarJson(leerStr("Archivo JSON: ")) ? "[OK] Guardado.\n" : "[ERROR] No se pudo guardar.\n"); break;
                case 6: cout << (arbol.cargarJson(leerStr("Archivo JSON: ")) ? "[OK] Cargado.\n" : "[ERROR] No se pudo cargar.\n"); break;
                case 0: cout << "\nHasta luego!\n"; break;
                default: cout << "\n[ERROR] Opcion invalida.\n";
            }
        } while (op != 0);
    }
};

int main() {
    Aplicacion app;
    app.ejecutar();
    return 0;
}