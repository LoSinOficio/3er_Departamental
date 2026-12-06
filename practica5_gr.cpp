#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <list>
#include <map>
#include <queue>
#include <string>
#include <limits>
#include <algorithm>

using namespace std;

// ---------------------------------------------------------
// Estructuras base: NodoTramo
// ---------------------------------------------------------
struct NodoTramo {
    string ni;
    string nf;
    string a;
    int tiempo;
    double cost;

    void mostrar() const {
        cout << "(" << ni << ", " << nf
             << ", a:" << a
             << ", tiempo:" << tiempo
             << ", cost:" << cost << ")";
    }

    string toJson() const {
        ostringstream s;
        s << "{\"ni\":\"" << ni
          << "\",\"nf\":\"" << nf
          << "\",\"a\":\"" << a
          << "\",\"tiempo\":" << tiempo
          << ",\"cost\":" << cost << "}";
        return s.str();
    }
};

// ---------------------------------------------------------
// Clase GrafoCuaderno: representa G = (V, A) y path
// ---------------------------------------------------------
class GrafoCuaderno {
private:
    string nombre;
    vector<string> V;
    vector<NodoTramo> A;
    list<NodoTramo> path;

public:
    explicit GrafoCuaderno(const string& n = "G1") : nombre(n) {}

    string getNombre() const { return nombre; }

    bool existeVertice(const string& v) const {
        return find(V.begin(), V.end(), v) != V.end();
    }

    void agregarVertice(const string& v) {
        if (!v.empty() && !existeVertice(v)) {
            V.push_back(v);
        }
    }

    void agregarTramo(const string& ni, const string& nf, const string& a, int tiempo, double cost) {
        agregarVertice(ni);
        agregarVertice(nf);
        A.push_back({ni, nf, a.substr(0, 3), tiempo, cost});
    }

    void agregarAPath(const string& ni, const string& nf, const string& a, int tiempo, double cost) {
        agregarVertice(ni);
        agregarVertice(nf);
        path.push_back({ni, nf, a.substr(0, 3), tiempo, cost});
    }

    bool editarVertice(const string& actual, const string& nuevo) {
        if (nuevo.empty() || existeVertice(nuevo)) return false;
        vector<string>::iterator it = find(V.begin(), V.end(), actual);
        if (it == V.end()) return false;
        *it = nuevo;

        for (size_t i = 0; i < A.size(); ++i) {
            if (A[i].ni == actual) A[i].ni = nuevo;
            if (A[i].nf == actual) A[i].nf = nuevo;
        }
        for (list<NodoTramo>::iterator p = path.begin(); p != path.end(); ++p) {
            if (p->ni == actual) p->ni = nuevo;
            if (p->nf == actual) p->nf = nuevo;
        }
        return true;
    }

    bool eliminarVertice(const string& v) {
        vector<string>::iterator it = find(V.begin(), V.end(), v);
        if (it == V.end()) return false;
        V.erase(it);

        for (size_t i = 0; i < A.size(); ) {
            if (A[i].ni == v || A[i].nf == v) {
                A.erase(A.begin() + static_cast<long>(i));
            } else {
                ++i;
            }
        }
        return true;
    }

    bool editarTramo(size_t idx, const string& ni, const string& nf, const string& a, int tiempo, double cost) {
        if (idx >= A.size()) return false;
        A[idx] = {ni, nf, a.substr(0, 3), tiempo, cost};
        agregarVertice(ni);
        agregarVertice(nf);
        return true;
    }

    bool eliminarTramo(size_t idx) {
        if (idx >= A.size()) return false;
        A.erase(A.begin() + static_cast<long>(idx));
        return true;
    }

    void limpiarPath() {
        path.clear();
    }

    // ---------------------------------------------------------
    // Ruta mas corta con Dijkstra (criterio: 't' tiempo, 'c' cost)
    // ---------------------------------------------------------
    void calcularRutaMasCorta(const string& origen, const string& destino, char criterio, bool guardarEnPath) {
        if (!existeVertice(origen) || !existeVertice(destino)) {
            cout << "Origen o destino no existe en V.\n";
            return;
        }

        const double INF = numeric_limits<double>::infinity();
        map<string, double> dist;
        map<string, string> padre;
        map<string, NodoTramo> tramoPrevio;

        for (size_t i = 0; i < V.size(); ++i) {
            dist[V[i]] = INF;
        }
        dist[origen] = 0.0;

        typedef pair<double, string> Estado;
        priority_queue<Estado, vector<Estado>, greater<Estado> > pq;
        pq.push(make_pair(0.0, origen));

        while (!pq.empty()) {
            double dAct = pq.top().first;
            string u = pq.top().second;
            pq.pop();

            if (dAct > dist[u]) continue;
            if (u == destino) break;

            for (size_t i = 0; i < A.size(); ++i) {
                if (A[i].ni == u) {
                    string v = A[i].nf;
                    double peso = (criterio == 'c') ? A[i].cost : static_cast<double>(A[i].tiempo);
                    if (peso < 0) continue;

                    if (dist[u] + peso < dist[v]) {
                        dist[v] = dist[u] + peso;
                        padre[v] = u;
                        tramoPrevio[v] = A[i];
                        pq.push(make_pair(dist[v], v));
                    }
                }
            }
        }

        if (dist[destino] == INF) {
            cout << "No existe ruta de " << origen << " a " << destino << ".\n";
            return;
        }

        vector<NodoTramo> ruta;
        string actual = destino;
        while (actual != origen) {
            ruta.push_back(tramoPrevio[actual]);
            actual = padre[actual];
        }
        reverse(ruta.begin(), ruta.end());

        int tTotal = 0;
        double cTotal = 0.0;
        cout << "\nRuta mas corta (" << origen << " -> " << destino << ") por "
             << (criterio == 'c' ? "cost" : "tiempo") << ":\n";

        if (guardarEnPath) path.clear();
        for (size_t i = 0; i < ruta.size(); ++i) {
            cout << "  ";
            ruta[i].mostrar();
            cout << "\n";
            tTotal += ruta[i].tiempo;
            cTotal += ruta[i].cost;
            if (guardarEnPath) path.push_back(ruta[i]);
        }
        cout << "  Total -> tiempo: " << tTotal << " | cost: " << cTotal << "\n";
        if (guardarEnPath) cout << "  [Ruta guardada en path]\n";
    }

    size_t numVertices() const { return V.size(); }
    size_t numTramos() const { return A.size(); }

    void listarVertices() const {
        cout << "\nVertices:\n";
        for (size_t i = 0; i < V.size(); ++i) {
            cout << "  " << (i + 1) << ". " << V[i] << "\n";
        }
    }

    void listarTramos() const {
        cout << "\nTramos:\n";
        for (size_t i = 0; i < A.size(); ++i) {
            cout << "  " << (i + 1) << ". ";
            A[i].mostrar();
            cout << "\n";
        }
    }

    void mostrarEstructura() const {
        cout << "\n===== GRAFO [" << nombre << "] : G = (V, A) Y PATH =====\n";

        cout << "V = { ";
        for (size_t i = 0; i < V.size(); ++i) {
            cout << V[i] << (i + 1 < V.size() ? ", " : "");
        }
        cout << " }\n";

        cout << "A = { ";
        for (size_t i = 0; i < A.size(); ++i) {
            cout << A[i].a << (i + 1 < A.size() ? ", " : "");
        }
        cout << " }\n";

        cout << "\nTramos registrados:\n";
        if (A.empty()) {
            cout << "  (sin tramos)\n";
        } else {
            for (size_t i = 0; i < A.size(); ++i) {
                cout << "  [" << (i + 1) << "] ";
                A[i].mostrar();
                cout << "\n";
            }
        }

        cout << "\nPath (list<Nodo>):\n";
        if (path.empty()) {
            cout << "  (ruta vacia)\n";
        } else {
            int tTotal = 0;
            double cTotal = 0.0;
            for (list<NodoTramo>::const_iterator it = path.begin(); it != path.end(); ++it) {
                cout << "  ";
                it->mostrar();
                cout << "\n";
                tTotal += it->tiempo;
                cTotal += it->cost;
            }
            cout << "  Total -> tiempo: " << tTotal << " | cost: " << cTotal << "\n";
        }
    }

    string toJson() const {
        ostringstream s;
        s << "{\"nombre\":\"" << nombre << "\",\"V\":[";
        for (size_t i = 0; i < V.size(); ++i) {
            s << (i ? "," : "") << "\"" << V[i] << "\"";
        }
        s << "],\"A\":[";
        for (size_t i = 0; i < A.size(); ++i) {
            s << (i ? "," : "") << A[i].toJson();
        }
        s << "],\"path\":[";
        bool first = true;
        for (list<NodoTramo>::const_iterator it = path.begin(); it != path.end(); ++it) {
            s << (first ? "" : ",") << it->toJson();
            first = false;
        }
        s << "]}";
        return s.str();
    }
};

// ---------------------------------------------------------
// Clase Aplicacion: maneja la interaccion y persistencia JSON
// ---------------------------------------------------------
class Aplicacion {
private:
    map<string, GrafoCuaderno> grafos;
    string activo;
    string archivoJson;

    static int leerEntero(const string& mensaje, int minimo = numeric_limits<int>::min(),
                          int maximo = numeric_limits<int>::max()) {
        int valor;
        while (true) {
            cout << mensaje;
            if (cin >> valor && valor >= minimo && valor <= maximo) {
                return valor;
            }
            cout << "Entrada invalida.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    static double leerDouble(const string& mensaje) {
        double valor;
        while (true) {
            cout << mensaje;
            if (cin >> valor) {
                return valor;
            }
            cout << "Entrada invalida.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    static string leerPalabra(const string& mensaje) {
        string s;
        cout << mensaje;
        cin >> s;
        return s;
    }

    bool validarActivo() const {
        if (activo.empty() || grafos.find(activo) == grafos.end()) {
            cout << "Primero crea o selecciona un grafo en la opcion 1.\n";
            return false;
        }
        return true;
    }

    static string extraerStr(const string& bloque, const string& clave) {
        string pat = "\"" + clave + "\":\"";
        size_t pos = bloque.find(pat);
        if (pos == string::npos) return "";
        pos += pat.size();
        size_t fin = bloque.find("\"", pos);
        return (fin == string::npos) ? "" : bloque.substr(pos, fin - pos);
    }

    static double extraerNum(const string& bloque, const string& clave) {
        string pat = "\"" + clave + "\":";
        size_t pos = bloque.find(pat);
        if (pos == string::npos) return 0.0;
        return stod(bloque.substr(pos + pat.size()));
    }

    void guardarEnJson() const {
        if (grafos.empty()) {
            cout << "No hay grafos para guardar.\n";
            return;
        }
        ofstream out(archivoJson.c_str());
        if (!out) {
            cout << "No se pudo abrir el archivo para guardar.\n";
            return;
        }
        out << "{\"grafos\":[";
        bool first = true;
        for (map<string, GrafoCuaderno>::const_iterator it = grafos.begin(); it != grafos.end(); ++it) {
            out << (first ? "" : ",") << it->second.toJson();
            first = false;
        }
        out << "]}\n";
        cout << "Guardado en " << archivoJson << ".\n";
    }

    void cargarDesdeJson() {
        ifstream in(archivoJson.c_str());
        if (!in) {
            cout << "No se encontro el archivo " << archivoJson << ".\n";
            return;
        }
        string txt((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
        grafos.clear();

        size_t pos = 0;
        while ((pos = txt.find("{\"nombre\":\"", pos)) != string::npos) {
            string nom = extraerStr(txt.substr(pos), "nombre");
            GrafoCuaderno g(nom);

            size_t vIni = txt.find("\"V\":[", pos), vFin = txt.find("]", vIni);
            if (vIni != string::npos && vFin != string::npos) {
                string subV = txt.substr(vIni + 5, vFin - vIni - 5);
                size_t q = 0;
                while ((q = subV.find("\"", q)) != string::npos) {
                    size_t q2 = subV.find("\"", q + 1);
                    if (q2 == string::npos) break;
                    g.agregarVertice(subV.substr(q + 1, q2 - q - 1));
                    q = q2 + 1;
                }
            }

            size_t aIni = txt.find("\"A\":[", pos), aFin = txt.find("]", aIni);
            if (aIni != string::npos && aFin != string::npos) {
                string subA = txt.substr(aIni + 4, aFin - aIni - 4);
                size_t o = 0;
                while ((o = subA.find("{\"ni\":", o)) != string::npos) {
                    size_t o2 = subA.find("}", o);
                    string item = subA.substr(o, o2 - o + 1);
                    g.agregarTramo(extraerStr(item, "ni"), extraerStr(item, "nf"),
                                   extraerStr(item, "a"), static_cast<int>(extraerNum(item, "tiempo")),
                                   extraerNum(item, "cost"));
                    o = o2 + 1;
                }
            }

            size_t pIni = txt.find("\"path\":[", pos), pFin = txt.find("]", pIni);
            if (pIni != string::npos && pFin != string::npos) {
                string subP = txt.substr(pIni + 8, pFin - pIni - 8);
                size_t o = 0;
                while ((o = subP.find("{\"ni\":", o)) != string::npos) {
                    size_t o2 = subP.find("}", o);
                    string item = subP.substr(o, o2 - o + 1);
                    g.agregarAPath(extraerStr(item, "ni"), extraerStr(item, "nf"),
                                   extraerStr(item, "a"), static_cast<int>(extraerNum(item, "tiempo")),
                                   extraerNum(item, "cost"));
                    o = o2 + 1;
                }
            }

            if (!nom.empty()) {
                grafos[nom] = g;
                activo = nom;
            }
            pos = (pFin != string::npos) ? pFin : pos + 10;
        }
        cout << "Cargados " << grafos.size() << " grafo(s) desde " << archivoJson << ".\n";
    }

    void editarElemento() {
        if (!validarActivo()) return;
        GrafoCuaderno& g = grafos[activo];
        int tipo = leerEntero("1. Editar vertice\n2. Editar tramo\nOpcion: ", 1, 2);

        if (tipo == 1) {
            if (g.numVertices() == 0) { cout << "Sin vertices.\n"; return; }
            g.listarVertices();
            string actual = leerPalabra("Vertice actual: ");
            string nuevo  = leerPalabra("Nuevo vertice: ");
            cout << (g.editarVertice(actual, nuevo) ? "Vertice actualizado.\n" : "No se pudo editar.\n");
        } else {
            if (g.numTramos() == 0) { cout << "Sin tramos.\n"; return; }
            g.listarTramos();
            int idx = leerEntero("Numero de tramo: ", 1, static_cast<int>(g.numTramos()));
            string ni = leerPalabra("Nuevo ni: ");
            string nf = leerPalabra("Nuevo nf: ");
            string a  = leerPalabra("Nueva etiqueta (a): ");
            int t     = leerEntero("Nuevo tiempo: ");
            double c  = leerDouble("Nuevo cost: ");
            cout << (g.editarTramo(static_cast<size_t>(idx - 1), ni, nf, a, t, c)
                        ? "Tramo actualizado.\n" : "No se pudo editar.\n");
        }
    }

    void eliminarElemento() {
        if (!validarActivo()) return;
        GrafoCuaderno& g = grafos[activo];
        int tipo = leerEntero("1. Eliminar vertice\n2. Eliminar tramo\n3. Limpiar path\nOpcion: ", 1, 3);

        if (tipo == 1) {
            if (g.numVertices() == 0) { cout << "Sin vertices.\n"; return; }
            g.listarVertices();
            string v = leerPalabra("Vertice a eliminar: ");
            cout << (g.eliminarVertice(v) ? "Vertice eliminado.\n" : "No encontrado.\n");
        } else if (tipo == 2) {
            if (g.numTramos() == 0) { cout << "Sin tramos.\n"; return; }
            g.listarTramos();
            int idx = leerEntero("Numero de tramo: ", 1, static_cast<int>(g.numTramos()));
            cout << (g.eliminarTramo(static_cast<size_t>(idx - 1)) ? "Tramo eliminado.\n" : "No se pudo eliminar.\n");
        } else {
            g.limpiarPath();
            cout << "Path vaciado.\n";
        }
    }

    void buscarRutaCorta() {
        if (!validarActivo()) return;
        GrafoCuaderno& g = grafos[activo];
        if (g.numVertices() == 0) { cout << "Sin vertices.\n"; return; }
        g.listarVertices();
        string origen  = leerPalabra("Vertice origen: ");
        string destino = leerPalabra("Vertice destino: ");
        int crit = leerEntero("Optimizar por (1. tiempo | 2. cost): ", 1, 2);
        int guardar = leerEntero("Guardar resultado en path? (1. Si | 0. No): ", 0, 1);
        g.calcularRutaMasCorta(origen, destino, (crit == 2 ? 'c' : 't'), guardar == 1);
    }

    void mostrarMenu() const {
        cout << "\n=========================================================\n"
             << "     MENU - GESTION DE MULTIPLES GRAFOS Y PATH (JSON)    \n"
             << "     Grafo activo: " << (activo.empty() ? "Ninguno" : activo) << "\n"
             << "=========================================================\n"
             << "1. Crear o seleccionar grafo activo\n"
             << "2. Agregar vertice a V (en grafo activo)\n"
             << "3. Agregar tramo a A (ni, nf, a, tiempo, cost)\n"
             << "4. Agregar tramo a path (list<Nodo>)\n"
             << "5. Elegir que grafo quieres ver\n"
             << "6. Guardar todos los grafos en archivo JSON\n"
             << "7. Cargar grafos desde archivo JSON\n"
             << "8. Editar elemento existente en memoria RAM\n"
             << "9. Eliminar elemento existente en memoria RAM\n"
             << "10. Calcular ruta mas corta (Dijkstra)\n"
             << "11. Salir\n";
    }

public:
    explicit Aplicacion(const string& archivo = "grafos_cuaderno.json") : archivoJson(archivo) {}

    void ejecutar() {
        int opcion;
        do {
            mostrarMenu();
            opcion = leerEntero("Selecciona una opcion: ", 1, 11);

            switch (opcion) {
                case 1: {
                    for (map<string, GrafoCuaderno>::const_iterator it = grafos.begin(); it != grafos.end(); ++it) {
                        cout << " - " << it->first << (it->first == activo ? " [ACTIVO]" : "") << "\n";
                    }
                    string nom = leerPalabra("Nombre del grafo: ");
                    if (grafos.find(nom) == grafos.end()) {
                        grafos[nom] = GrafoCuaderno(nom);
                    }
                    activo = nom;
                    break;
                }
                case 2: {
                    if (!validarActivo()) break;
                    int cant = leerEntero("Cuantos vertices deseas agregar?: ", 0, 1000);
                    for (int i = 0; i < cant; ++i) {
                        grafos[activo].agregarVertice(leerPalabra("Vertice: "));
                    }
                    break;
                }
                case 3: {
                    if (!validarActivo()) break;
                    int cant = leerEntero("Cuantos tramos deseas agregar a A?: ", 0, 1000);
                    for (int i = 0; i < cant; ++i) {
                        string ni = leerPalabra("ni: ");
                        string nf = leerPalabra("nf: ");
                        string a  = leerPalabra("a: ");
                        int t     = leerEntero("tiempo: ");
                        double c  = leerDouble("cost: ");
                        grafos[activo].agregarTramo(ni, nf, a, t, c);
                    }
                    break;
                }
                case 4: {
                    if (!validarActivo()) break;
                    int cant = leerEntero("Cuantos tramos deseas agregar a path?: ", 0, 1000);
                    for (int i = 0; i < cant; ++i) {
                        string ni = leerPalabra("ni: ");
                        string nf = leerPalabra("nf: ");
                        string a  = leerPalabra("a: ");
                        int t     = leerEntero("tiempo: ");
                        double c  = leerDouble("cost: ");
                        grafos[activo].agregarAPath(ni, nf, a, t, c);
                    }
                    break;
                }
                case 5: {
                    if (grafos.empty()) { cout << "No hay grafos registrados.\n"; break; }
                    for (map<string, GrafoCuaderno>::const_iterator it = grafos.begin(); it != grafos.end(); ++it) {
                        cout << " - " << it->first << "\n";
                    }
                    string nom = leerPalabra("Que grafo quieres ver?: ");
                    map<string, GrafoCuaderno>::const_iterator it = grafos.find(nom);
                    if (it != grafos.end()) it->second.mostrarEstructura();
                    else cout << "No existe el grafo.\n";
                    break;
                }
                case 6:
                    guardarEnJson();
                    break;
                case 7:
                    cargarDesdeJson();
                    break;
                case 8:
                    editarElemento();
                    break;
                case 9:
                    eliminarElemento();
                    break;
                case 10:
                    buscarRutaCorta();
                    break;
                case 11:
                    cout << "Hasta luego.\n";
                    break;
            }
        } while (opcion != 11);
    }
};

int main() {
    Aplicacion app("grafos_cuaderno.json");
    app.ejecutar();
    return 0;
}