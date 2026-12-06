#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <list>
#include <queue>
#include <map>
#include <string>
#include <limits>
#include <algorithm>

using namespace std;

struct Nodo { int id; string et; };
struct Tramo { int ni, nf; string a; double tiempo, cost; };

class Grafo {
private:
    void imprimirRuta(const vector<int>& ruta, const string& titulo) const {
        if (ruta.empty()) { cout << "No existe ruta.\n"; return; }
        cout << titulo << ": ";
        for (size_t i = 0; i < ruta.size(); ++i)
            cout << ruta[i] << (i + 1 < ruta.size() ? " -- " : "\n");
    }

    double pesoTramo(const Tramo& t, int criterio) const {
        return (criterio == 1) ? t.tiempo : t.cost;
    }

public:
    string nombre;
    vector<Nodo> V;
    vector<Tramo> A;
    list<Nodo> path;

    Grafo(string n = "") : nombre(n) {}

    bool addVertice(int id, string et = "") {
        for (size_t i = 0; i < V.size(); ++i) if (V[i].id == id) return false;
        V.push_back({id, et.empty() ? "V" + to_string(id) : et});
        return true;
    }

    void addTramo(int ni, int nf, string a, double t, double c) {
        addVertice(ni); addVertice(nf);
        A.push_back({ni, nf, a, t, c});
    }

    bool addPath(int id) {
        for (size_t i = 0; i < V.size(); ++i)
            if (V[i].id == id) { path.push_back(V[i]); return true; }
        return false;
    }

    void mostrar() const {
        cout << "\n--- Grafo: " << nombre << " ---\nV: ";
        for (size_t i = 0; i < V.size(); ++i) cout << V[i].id << "(" << V[i].et << ") ";
        cout << "\nA:\n";
        for (size_t i = 0; i < A.size(); ++i)
            cout << "  [" << i << "] " << A[i].ni << "--" << A[i].nf
                 << " (" << A[i].a << ", t=" << A[i].tiempo << ", c=" << A[i].cost << ")\n";
        cout << "path: ";
        for (list<Nodo>::const_iterator it = path.begin(); it != path.end(); ++it) cout << it->id << " ";
        cout << "\n";
    }

    void bfs(int inicio) const {
        map<int, bool> vis; queue<int> q;
        vis[inicio] = true; q.push(inicio);
        cout << "BFS: ";
        while (!q.empty()) {
            int u = q.front(); q.pop(); cout << u << " ";
            for (size_t i = 0; i < A.size(); ++i) {
                int v = (A[i].ni == u) ? A[i].nf : (A[i].nf == u ? A[i].ni : -1);
                if (v != -1 && !vis[v]) { vis[v] = true; q.push(v); }
            }
        }
        cout << "\n";
    }

    void rutaMasCortaPasos(int origen, int destino) const {
        map<int, bool> vis; map<int, int> padre; queue<int> q;
        vis[origen] = true; padre[origen] = -1; q.push(origen);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            if (u == destino) break;
            for (size_t i = 0; i < A.size(); ++i) {
                int v = (A[i].ni == u) ? A[i].nf : (A[i].nf == u ? A[i].ni : -1);
                if (v != -1 && !vis[v]) { vis[v] = true; padre[v] = u; q.push(v); }
            }
        }
        if (!vis[destino]) { cout << "No hay ruta de " << origen << " a " << destino << ".\n"; return; }
        vector<int> ruta;
        for (int curr = destino; curr != -1; curr = padre[curr]) ruta.push_back(curr);
        reverse(ruta.begin(), ruta.end());
        imprimirRuta(ruta, "Ruta mas corta (menos tramos)");
    }

    // criterio: 1 = tiempo, 2 = cost
    void rutaMasCortaPeso(int origen, int destino, int criterio) const {
        const double INF = numeric_limits<double>::infinity();
        map<int, double> dist; map<int, int> padre;
        for (size_t i = 0; i < V.size(); ++i) { dist[V[i].id] = INF; padre[V[i].id] = -1; }
        if (dist.find(origen) == dist.end() || dist.find(destino) == dist.end()) {
            cout << "Vertice inexistente en V.\n"; return;
        }
        dist[origen] = 0.0;
        for (size_t k = 0; k < V.size(); ++k) {
            int u = -1; double mejor = INF;
            for (size_t i = 0; i < V.size(); ++i) {
                int id = V[i].id;
                if (dist[id] < mejor) { mejor = dist[id]; u = id; }
            }
            if (u == -1 || u == destino) break;
            for (size_t i = 0; i < A.size(); ++i) {
                int v = -1;
                if (A[i].ni == u) v = A[i].nf;
                else if (A[i].nf == u) v = A[i].ni;
                if (v != -1) {
                    double nd = dist[u] + pesoTramo(A[i], criterio);
                    if (nd < dist[v]) { dist[v] = nd; padre[v] = u; }
                }
            }
        }
        if (dist[destino] == INF) { cout << "No hay ruta de " << origen << " a " << destino << ".\n"; return; }
        vector<int> ruta;
        for (int curr = destino; curr != -1; curr = padre[curr]) ruta.push_back(curr);
        reverse(ruta.begin(), ruta.end());
        string etq = (criterio == 1) ? "tiempo" : "cost";
        imprimirRuta(ruta, "Ruta mas corta por " + etq + " (" + to_string(dist[destino]) + ")");
    }

    string toJson() const {
        ostringstream s;
        s << "{\"nombre\":\"" << nombre << "\",\"V\":[";
        for (size_t i = 0; i < V.size(); ++i)
            s << (i ? "," : "") << "{\"id\":" << V[i].id << ",\"et\":\"" << V[i].et << "\"}";
        s << "],\"A\":[";
        for (size_t i = 0; i < A.size(); ++i)
            s << (i ? "," : "") << "{\"ni\":" << A[i].ni << ",\"nf\":" << A[i].nf
              << ",\"a\":\"" << A[i].a << "\",\"t\":" << A[i].tiempo << ",\"c\":" << A[i].cost << "}";
        s << "],\"path\":[";
        bool first = true;
        for (list<Nodo>::const_iterator it = path.begin(); it != path.end(); ++it) {
            s << (first ? "" : ",") << "{\"id\":" << it->id << ",\"et\":\"" << it->et << "\"}";
            first = false;
        }
        s << "]}";
        return s.str();
    }
};

class Aplicacion {
    map<string, Grafo> grafos;
    string activo;

    int leerInt(string msg) {
        int x;
        while (cout << msg && !(cin >> x)) {
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return x;
    }

    double leerDbl(string msg) {
        double x;
        while (cout << msg && !(cin >> x)) {
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return x;
    }

    string leerStr(string msg) {
        string s; cout << msg; getline(cin, s); return s;
    }

    bool ok() {
        if (activo.empty()) { cout << "Sin grafo activo.\n"; return false; }
        return true;
    }

    void guardarJson() {
        ofstream out(leerStr("Archivo JSON: "));
        out << "{\"grafos\":[";
        bool first = true;
        for (map<string, Grafo>::iterator it = grafos.begin(); it != grafos.end(); ++it) {
            out << (first ? "" : ",") << it->second.toJson(); first = false;
        }
        out << "]}\n";
        cout << "Guardado.\n";
    }

    void cargarJson() {
        ifstream in(leerStr("Archivo JSON: "));
        if (!in) { cout << "No se pudo abrir.\n"; return; }
        string txt((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
        size_t pos = 0;
        while ((pos = txt.find("\"nombre\":\"", pos)) != string::npos) {
            size_t n1 = pos + 10, n2 = txt.find("\"", n1);
            string nom = txt.substr(n1, n2 - n1);
            Grafo g(nom);
            size_t p = 0;
            while ((p = txt.find("{\"id\":", p)) != string::npos && p < txt.find("\"nombre\":\"", n2)) {
                int id = stoi(txt.substr(p + 6));
                size_t e1 = txt.find("\"et\":\"", p) + 6, e2 = txt.find("\"", e1);
                g.addVertice(id, txt.substr(e1, e2 - e1)); p = e2;
            }
            p = 0;
            while ((p = txt.find("{\"ni\":", p)) != string::npos && p < txt.find("\"nombre\":\"", n2)) {
                int ni = stoi(txt.substr(p + 6));
                int nf = stoi(txt.substr(txt.find("\"nf\":", p) + 5));
                size_t a1 = txt.find("\"a\":\"", p) + 5, a2 = txt.find("\"", a1);
                double t = stod(txt.substr(txt.find("\"t\":", p) + 4));
                double c = stod(txt.substr(txt.find("\"c\":", p) + 4));
                g.addTramo(ni, nf, txt.substr(a1, a2 - a1), t, c); p = a2;
            }
            grafos[nom] = g; activo = nom; pos = n2;
        }
        cout << "Cargado.\n";
    }

    void editar() {
        if (!ok()) return;
        Grafo& g = grafos[activo];
        int op = leerInt("1. Editar vertice  2. Editar tramo: ");
        if (op == 1) {
            int id = leerInt("ID: ");
            for (size_t i = 0; i < g.V.size(); ++i)
                if (g.V[i].id == id) g.V[i].et = leerStr("Nueva etiqueta: ");
        } else if (op == 2) {
            size_t i = leerInt("Indice tramo: ");
            if (i < g.A.size()) {
                g.A[i].ni = leerInt("ni: "); g.A[i].nf = leerInt("nf: ");
                g.A[i].a = leerStr("a: "); g.A[i].tiempo = leerDbl("tiempo: "); g.A[i].cost = leerDbl("cost: ");
            }
        }
    }

    void eliminar() {
        if (!ok()) return;
        Grafo& g = grafos[activo];
        int op = leerInt("1. Vertice  2. Tramo  3. Path  4. Grafo: ");
        if (op == 1) {
            int id = leerInt("ID: ");
            for (size_t i = 0; i < g.V.size(); ) if (g.V[i].id == id) g.V.erase(g.V.begin() + i); else ++i;
            for (size_t i = 0; i < g.A.size(); ) if (g.A[i].ni == id || g.A[i].nf == id) g.A.erase(g.A.begin() + i); else ++i;
        } else if (op == 2) {
            size_t i = leerInt("Indice tramo: ");
            if (i < g.A.size()) g.A.erase(g.A.begin() + i);
        } else if (op == 3) {
            if (!g.path.empty()) g.path.pop_back();
        } else if (op == 4) {
            grafos.erase(activo); activo.clear();
        }
    }

public:
    string getGrafoActivo() const { return activo; }

    void ejecutar() {
        int opcion;
        do {
            cout << "     MENU - GESTION DE MULTIPLES GRAFOS Y PATH (JSON)    \n";
            cout << "     Grafo activo: " << (getGrafoActivo().empty() ? "Ninguno" : getGrafoActivo()) << "\n";
            cout << "=========================================================\n";
            cout << "1. Crear o seleccionar grafo activo\n";
            cout << "2. Agregar vertice a V (en grafo activo)\n";
            cout << "3. Agregar tramo a A (ni, nf, a, tiempo, cost)\n";
            cout << "4. Agregar tramo a path (list<Nodo>)\n";
            cout << "5. Elegir que grafo quieres ver\n";
            cout << "6. Guardar todos los grafos en archivo JSON\n";
            cout << "7. Cargar grafos desde archivo JSON\n";
            cout << "8. Editar elemento existente en memoria RAM\n";
            cout << "9. Eliminar elemento existente en memoria RAM\n";
            cout << "10. Salir\n";
            opcion = leerInt("Selecciona una opcion: ");

            if (opcion == 1) {
                string nom = leerStr("Nombre del grafo: ");
                if (grafos.find(nom) == grafos.end()) grafos[nom] = Grafo(nom);
                activo = nom;
            } else if (opcion == 2 && ok()) {
                grafos[activo].addVertice(leerInt("ID: "), leerStr("Etiqueta: "));
            } else if (opcion == 3 && ok()) {
                grafos[activo].addTramo(leerInt("ni: "), leerInt("nf: "), leerStr("a: "), leerDbl("tiempo: "), leerDbl("cost: "));
            } else if (opcion == 4 && ok()) {
                if (!grafos[activo].addPath(leerInt("ID nodo a path: "))) cout << "No existe en V.\n";
            } else if (opcion == 5) {
                for (map<string, Grafo>::iterator it = grafos.begin(); it != grafos.end(); ++it)
                    cout << " - " << it->first << "\n";
                string nom = leerStr("Cual ver: ");
                if (grafos.find(nom) != grafos.end()) {
                    Grafo& g = grafos[nom];
                    g.mostrar();
                    int opR = leerInt("1. BFS  2. Ruta corta (tramos)  3. Ruta corta (tiempo)  4. Ruta corta (cost)  0. Nada: ");
                    if (opR == 1) g.bfs(leerInt("Inicio: "));
                    else if (opR == 2) g.rutaMasCortaPasos(leerInt("Origen: "), leerInt("Destino: "));
                    else if (opR == 3) g.rutaMasCortaPeso(leerInt("Origen: "), leerInt("Destino: "), 1);
                    else if (opR == 4) g.rutaMasCortaPeso(leerInt("Origen: "), leerInt("Destino: "), 2);
                }
            } else if (opcion == 6) guardarJson();
            else if (opcion == 7) cargarJson();
            else if (opcion == 8) editar();
            else if (opcion == 9) eliminar();
        } while (opcion != 10);
    }
};

int main() {
    Aplicacion app;
    app.ejecutar();
    return 0;
}