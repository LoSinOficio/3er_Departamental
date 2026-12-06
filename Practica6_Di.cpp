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

struct ArcoDirigido {
    string ni, nf, a;
    int tiempo;
    double cost;

    void mostrar() const {
        cout << "(" << ni << " -> " << nf << ", a:" << a
             << ", tiempo:" << tiempo << ", cost:" << cost << ")";
    }

    string json() const {
        ostringstream s;
        s << "{\"ni\":\"" << ni << "\",\"nf\":\"" << nf << "\",\"a\":\"" << a
          << "\",\"tiempo\":" << tiempo << ",\"cost\":" << cost << "}";
        return s.str();
    }
};

class DigrafoCuaderno {
public:
    string nombre;
    vector<string> V;
    vector<ArcoDirigido> A;
    list<ArcoDirigido> path;

    DigrafoCuaderno(const string& n = "D1") : nombre(n) {}

    bool existeV(const string& v) const {
        return find(V.begin(), V.end(), v) != V.end();
    }

    void addV(const string& v) {
        if (!v.empty() && !existeV(v)) V.push_back(v);
    }

    bool delV(const string& v) {
        vector<string>::iterator it = find(V.begin(), V.end(), v);
        if (it == V.end()) return false;
        V.erase(it);
        return true;
    }

    void addA(const string& ni, const string& nf, const string& a, int t, double c) {
        addV(ni); addV(nf); A.push_back({ni, nf, a.substr(0, 3), t, c});
    }

    void addP(const string& ni, const string& nf, const string& a, int t, double c) {
        addV(ni); addV(nf); path.push_back({ni, nf, a.substr(0, 3), t, c});
    }

    // Ruta mas corta dirigida con Dijkstra (criterio: 't' tiempo, 'c' cost)
    void rutaMasCorta(const string& origen, const string& destino, char criterio, bool guardarEnPath) {
        if (!existeV(origen) || !existeV(destino)) {
            cout << "Origen o destino no existe en V.\n";
            return;
        }

        const double INF = numeric_limits<double>::infinity();
        map<string, double> dist;
        map<string, string> padre;
        map<string, ArcoDirigido> arcoPrevio;

        for (size_t i = 0; i < V.size(); ++i) dist[V[i]] = INF;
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
                        arcoPrevio[v] = A[i];
                        pq.push(make_pair(dist[v], v));
                    }
                }
            }
        }

        if (dist[destino] == INF) {
            cout << "No existe ruta dirigida de " << origen << " -> " << destino << ".\n";
            return;
        }

        vector<ArcoDirigido> ruta;
        string actual = destino;
        while (actual != origen) {
            ruta.push_back(arcoPrevio[actual]);
            actual = padre[actual];
        }
        reverse(ruta.begin(), ruta.end());

        int tSum = 0;
        double cSum = 0.0;
        cout << "\nRuta mas corta (" << origen << " -> " << destino << ") por "
             << (criterio == 'c' ? "cost" : "tiempo") << ":\n";

        if (guardarEnPath) path.clear();
        for (size_t i = 0; i < ruta.size(); ++i) {
            cout << "  ";
            ruta[i].mostrar();
            cout << "\n";
            tSum += ruta[i].tiempo;
            cSum += ruta[i].cost;
            if (guardarEnPath) path.push_back(ruta[i]);
        }
        cout << "  Total -> tiempo: " << tSum << " | cost: " << cSum << "\n";
        if (guardarEnPath) cout << "  [Ruta guardada en path]\n";
    }

    void mostrar() const {
        cout << "\n=== DIGRAFO [" << nombre << "] ===\nV = { ";
        for (size_t i = 0; i < V.size(); ++i) cout << V[i] << (i + 1 < V.size() ? ", " : "");
        cout << " }\nA = { ";
        for (size_t i = 0; i < A.size(); ++i) cout << A[i].a << (i + 1 < A.size() ? ", " : "");
        cout << " }\nArcos (ni -> nf):\n";
        for (size_t i = 0; i < A.size(); ++i) {
            cout << "  [" << i + 1 << "] "; A[i].mostrar(); cout << "\n";
        }
        cout << "Path:\n";
        int tSum = 0; double cSum = 0.0;
        for (list<ArcoDirigido>::const_iterator it = path.begin(); it != path.end(); ++it) {
            cout << "  "; it->mostrar(); cout << "\n";
            tSum += it->tiempo; cSum += it->cost;
        }
        if (!path.empty()) cout << "  Total -> tiempo: " << tSum << " | cost: " << cSum << "\n";
    }

    string json() const {
        ostringstream s;
        s << "{\"nombre\":\"" << nombre << "\",\"V\":[";
        for (size_t i = 0; i < V.size(); ++i) s << (i ? "," : "") << "\"" << V[i] << "\"";
        s << "],\"A\":[";
        for (size_t i = 0; i < A.size(); ++i) s << (i ? "," : "") << A[i].json();
        s << "],\"path\":[";
        bool f = true;
        for (list<ArcoDirigido>::const_iterator it = path.begin(); it != path.end(); ++it) {
            s << (f ? "" : ",") << it->json(); f = false;
        }
        s << "]}";
        return s.str();
    }
};

class Aplicacion {
    map<string, DigrafoCuaderno> digrafos;
    string activo, archivo;

    int leerInt(const string& m) {
        int x; while (cout << m && !(cin >> x)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); }
        return x;
    }

    double leerDbl(const string& m) {
        double x; while (cout << m && !(cin >> x)) { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); }
        return x;
    }

    string leerStr(const string& m) { string s; cout << m; cin >> s; return s; }
    bool ok() const { return !activo.empty() && digrafos.find(activo) != digrafos.end(); }

    static string getStr(const string& b, const string& k) {
        string p = "\"" + k + "\":\""; size_t i = b.find(p); if (i == string::npos) return "";
        i += p.size(); size_t f = b.find("\"", i); return f == string::npos ? "" : b.substr(i, f - i);
    }

    static double getNum(const string& b, const string& k) {
        string p = "\"" + k + "\":"; size_t i = b.find(p);
        return i == string::npos ? 0.0 : stod(b.substr(i + p.size()));
    }

    void parseArcos(const string& txt, size_t pos, const string& tag, bool esPath, DigrafoCuaderno& d) {
        size_t ini = txt.find("\"" + tag + "\":[", pos), fin = txt.find("]", ini);
        if (ini == string::npos || fin == string::npos) return;
        string sub = txt.substr(ini + tag.size() + 3, fin - ini - tag.size() - 3);
        for (size_t o = 0; (o = sub.find("{\"ni\":", o)) != string::npos; ) {
            size_t o2 = sub.find("}", o); string it = sub.substr(o, o2 - o + 1);
            if (esPath) d.addP(getStr(it, "ni"), getStr(it, "nf"), getStr(it, "a"), (int)getNum(it, "tiempo"), getNum(it, "cost"));
            else d.addA(getStr(it, "ni"), getStr(it, "nf"), getStr(it, "a"), (int)getNum(it, "tiempo"), getNum(it, "cost"));
            o = o2 + 1;
        }
    }

    void guardar() const {
        if (digrafos.empty()) { cout << "Sin digrafos.\n"; return; }
        ofstream out(archivo.c_str()); out << "{\"digrafos\":["; bool f = true;
        for (map<string, DigrafoCuaderno>::const_iterator it = digrafos.begin(); it != digrafos.end(); ++it) {
            out << (f ? "" : ",") << it->second.json(); f = false;
        }
        out << "]}\n"; cout << "Guardado en " << archivo << "\n";
    }

    void cargar() {
        ifstream in(archivo.c_str()); if (!in) { cout << "No existe " << archivo << "\n"; return; }
        string txt((istreambuf_iterator<char>(in)), istreambuf_iterator<char>()); digrafos.clear();
        for (size_t pos = 0; (pos = txt.find("{\"nombre\":\"", pos)) != string::npos; pos += 10) {
            string nom = getStr(txt.substr(pos), "nombre"); if (nom.empty()) continue;
            DigrafoCuaderno d(nom);
            size_t v1 = txt.find("\"V\":[", pos), v2 = txt.find("]", v1);
            if (v1 != string::npos && v2 != string::npos) {
                string sub = txt.substr(v1 + 5, v2 - v1 - 5);
                for (size_t q = 0; (q = sub.find("\"", q)) != string::npos; ) {
                    size_t q2 = sub.find("\"", q + 1); if (q2 == string::npos) break;
                    d.addV(sub.substr(q + 1, q2 - q - 1)); q = q2 + 1;
                }
            }
            parseArcos(txt, pos, "A", false, d);
            parseArcos(txt, pos, "path", true, d);
            digrafos[nom] = d; activo = nom;
        }
        cout << "Cargados " << digrafos.size() << " digrafo(s).\n";
    }

    void editar() {
        if (!ok()) { cout << "Sin digrafo activo.\n"; return; }
        DigrafoCuaderno& d = digrafos[activo];
        for (size_t i = 0; i < d.A.size(); ++i) { cout << "  " << (i + 1) << ". "; d.A[i].mostrar(); cout << "\n"; }
        size_t i = static_cast<size_t>(leerInt("Numero de arco a editar: ")) - 1;
        if (i < d.A.size()) {
            string ni = leerStr("ni: "), nf = leerStr("nf: "), a = leerStr("a: ");
            d.A[i] = {ni, nf, a.substr(0, 3), leerInt("tiempo: "), leerDbl("cost: ")};
            d.addV(ni); d.addV(nf); cout << "Actualizado.\n";
        }
    }

    void eliminar() {
        int op = leerInt("1. Digrafo  2. Vertice  3. Arco: ");
        if (op == 1) {
            string n = leerStr("Nombre digrafo: ");
            if (digrafos.erase(n)) {
                if (activo == n) activo = digrafos.empty() ? "" : digrafos.begin()->first;
                cout << "Eliminado.\n";
            }
        } else if (op == 2 && ok()) {
            cout << (digrafos[activo].delV(leerStr("Vertice: ")) ? "Eliminado.\n" : "No existe.\n");
        } else if (op == 3 && ok()) {
            DigrafoCuaderno& d = digrafos[activo];
            for (size_t i = 0; i < d.A.size(); ++i) { cout << "  " << (i + 1) << ". "; d.A[i].mostrar(); cout << "\n"; }
            size_t i = static_cast<size_t>(leerInt("Numero de arco: ")) - 1;
            if (i < d.A.size()) { d.A.erase(d.A.begin() + static_cast<long>(i)); cout << "Eliminado.\n"; }
        }
    }

    void buscarRutaCorta() {
        if (!ok()) { cout << "Sin digrafo activo.\n"; return; }
        DigrafoCuaderno& d = digrafos[activo];
        string origen  = leerStr("Vertice origen: ");
        string destino = leerStr("Vertice destino: ");
        int crit = leerInt("Optimizar por (1. tiempo | 2. cost): ");
        int guardar = leerInt("Guardar resultado en path? (1. Si | 0. No): ");
        d.rutaMasCorta(origen, destino, (crit == 2 ? 'c' : 't'), guardar == 1);
    }

public:
    explicit Aplicacion(const string& f = "digrafos_cuaderno.json") : archivo(f) {}

    void ejecutar() {
        int op;
        do {
            cout << "\n=========================================================\n"
                 << "     MENU - GESTION DE MULTIPLES DIGRAFOS Y PATH (JSON)  \n"
                 << "     Digrafo activo: " << (activo.empty() ? "Ninguno" : activo) << "\n"
                 << "=========================================================\n"
                 << " 1. Crear o seleccionar digrafo activo\n"
                 << " 2. Agregar vertice a V (en digrafo activo)\n"
                 << " 3. Agregar arco dirigido a A (ni -> nf, a, tiempo, cost)\n"
                 << " 4. Agregar arco a path (list<Arco>)\n"
                 << " 5. Elegir que digrafo quieres ver\n"
                 << " 6. Guardar todos los digrafos en archivo JSON\n"
                 << " 7. Cargar digrafos desde archivo JSON\n"
                 << " 8. Editar elemento existente en memoria RAM\n"
                 << " 9. Eliminar elemento existente en memoria RAM\n"
                 << "10. Calcular ruta mas corta (Dijkstra)\n"
                 << "11. Salir\n"
                 << "=========================================================\n";
            op = leerInt("Selecciona una opcion: ");

            if (op == 1) {
                for (map<string, DigrafoCuaderno>::const_iterator it = digrafos.begin(); it != digrafos.end(); ++it)
                    cout << " - " << it->first << (it->first == activo ? " [ACTIVO]" : "") << "\n";
                string n = leerStr("Nombre: ");
                if (digrafos.find(n) == digrafos.end()) digrafos[n] = DigrafoCuaderno(n);
                activo = n;
            } else if (op == 2 && ok()) {
                int c = leerInt("Cantidad: ");
                for (int i = 0; i < c; ++i) digrafos[activo].addV(leerStr("Vertice: "));
            } else if (op == 3 && ok()) {
                int c = leerInt("Cantidad: ");
                for (int i = 0; i < c; ++i) digrafos[activo].addA(leerStr("ni: "), leerStr("nf: "), leerStr("a: "), leerInt("tiempo: "), leerDbl("cost: "));
            } else if (op == 4 && ok()) {
                int c = leerInt("Cantidad: ");
                for (int i = 0; i < c; ++i) digrafos[activo].addP(leerStr("ni: "), leerStr("nf: "), leerStr("a: "), leerInt("tiempo: "), leerDbl("cost: "));
            } else if (op == 5) {
                for (map<string, DigrafoCuaderno>::const_iterator it = digrafos.begin(); it != digrafos.end(); ++it)
                    cout << " - " << it->first << "\n";
                map<string, DigrafoCuaderno>::const_iterator it = digrafos.find(leerStr("Cual ver: "));
                if (it != digrafos.end()) it->second.mostrar();
            } else if (op == 6) guardar();
            else if (op == 7) cargar();
            else if (op == 8) editar();
            else if (op == 9) eliminar();
            else if (op == 10) buscarRutaCorta();
        } while (op != 11);
    }
};

int main() {
    Aplicacion app;
    app.ejecutar();
    return 0;
}