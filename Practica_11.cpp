#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <memory>
#include <limits>
#include <algorithm>

using namespace std;

// ==========================================
// UTILIDAD DE TEXTO Y FORMATO CSV (SRP)
// ==========================================
class UtilCSV {
public:
    static string limpiar(const string& s) {
        size_t ini = s.find_first_not_of(" \t\r\n");
        if (ini == string::npos) return "";
        size_t fin = s.find_last_not_of(" \t\r\n");
        return s.substr(ini, fin - ini + 1);
    }

    static bool parsearEnteroSeguro(const string& texto, int& salida) {
        string limp = limpiar(texto);
        if (limp.empty()) return false;
        try {
            size_t idx = 0;
            int val = stoi(limp, &idx);
            if (idx != limp.size()) return false;
            salida = val;
            return true;
        } catch (...) {
            return false;
        }
    }

    // Escapa un campo para CSV estandar (entrecomillado si contiene , " o saltos de linea)
    static string escaparCampoCSV(const string& campo) {
        bool necesitaComillas = campo.find_first_of(",\"\r\n") != string::npos;
        string escapado;
        escapado.reserve(campo.size() + 2);
        for (char c : campo) {
            if (c == '"') escapado += "\"\"";
            else escapado += c;
        }
        if (necesitaComillas) {
            return "\"" + escapado + "\"";
        }
        return escapado;
    }

    // Divide una linea CSV respetando campos entrecomillados
    static vector<string> parsearLineaCSV(const string& linea) {
        vector<string> campos;
        string actual;
        bool enComillas = false;

        for (size_t i = 0; i < linea.size(); ++i) {
            char c = linea[i];
            if (c == '"') {
                if (enComillas && i + 1 < linea.size() && linea[i + 1] == '"') {
                    actual += '"';
                    ++i;
                } else {
                    enComillas = !enComillas;
                }
            } else if (c == ',' && !enComillas) {
                campos.push_back(actual);
                actual.clear();
            } else {
                actual += c;
            }
        }
        campos.push_back(actual);
        return campos;
    }

    static vector<string> dividirPorSeparador(const string& texto, const string& sep) {
        vector<string> partes;
        if (texto.empty() || sep.empty()) return partes;

        size_t inicio = 0;
        size_t pos = 0;
        while ((pos = texto.find(sep, inicio)) != string::npos) {
            partes.push_back(texto.substr(inicio, pos - inicio));
            inicio = pos + sep.size();
        }
        partes.push_back(texto.substr(inicio));
        return partes;
    }

    // Escapa caracteres reservado para sub-estructuras dentro de una celda CSV
    static string escaparSubcampo(const string& texto) {
        string out = texto;
        auto reemplazar = [&](const string& buscar, const string& reemplazo) {
            size_t p = 0;
            while ((p = out.find(buscar, p)) != string::npos) {
                out.replace(p, buscar.size(), reemplazo);
                p += reemplazo.size();
            }
        };
        reemplazar("%", "%25");
        reemplazar("||", "%7C%7C");
        reemplazar("::", "%3A%3A");
        reemplazar("^^", "%5E%5E");
        return out;
    }

    static string desescaparSubcampo(const string& texto) {
        string out = texto;
        auto reemplazar = [&](const string& buscar, const string& reemplazo) {
            size_t p = 0;
            while ((p = out.find(buscar, p)) != string::npos) {
                out.replace(p, buscar.size(), reemplazo);
                p += reemplazo.size();
            }
        };
        reemplazar("^^", "^");
        reemplazar("::", ":");
        reemplazar("||", "|");
        reemplazar("%5E%5E", "^^");
        reemplazar("%3A%3A", "::");
        reemplazar("%7C%7C", "||");
        reemplazar("%25", "%");
        return out;
    }
};

// ==========================================
// 1. REGISTRO ESCOLAR DESCRIPTIVO (SRP)
// Permite describir alumnos, asignaturas, aulas, equipos, etc.
// con multiples descripciones por registro
// ==========================================
class RegistroEscolar {
private:
    string tipo;
    string etiqueta;
    vector<string> descripciones;

public:
    RegistroEscolar(string t = "asignatura",
                    string etq = "sin_etiqueta",
                    vector<string> descs = {})
        : tipo(move(t)), etiqueta(move(etq)), descripciones(move(descs)) {}

    const string& getTipo() const { return tipo; }
    const string& getEtiqueta() const { return etiqueta; }
    const vector<string>& getDescripciones() const { return descripciones; }

    void agregarDescripcion(const string& desc) {
        string limp = UtilCSV::limpiar(desc);
        if (!limp.empty()) {
            descripciones.push_back(limp);
        }
    }

    // Formato interno de registro: tipo::etiqueta::desc1^^desc2
    string aSubcadenaCSV() const {
        string tipoFinal = UtilCSV::limpiar(tipo).empty() ? "asignatura" : UtilCSV::limpiar(tipo);
        string etqFinal = UtilCSV::limpiar(etiqueta).empty() ? "sin_etiqueta" : UtilCSV::limpiar(etiqueta);

        string descsSerializados;
        for (size_t i = 0; i < descripciones.size(); ++i) {
            descsSerializados += UtilCSV::escaparSubcampo(descripciones[i]);
            if (i + 1 < descripciones.size()) {
                descsSerializados += "^^";
            }
        }

        return UtilCSV::escaparSubcampo(tipoFinal) + "::" +
               UtilCSV::escaparSubcampo(etqFinal) + "::" +
               descsSerializados;
    }

    static RegistroEscolar desdeSubcadenaCSV(const string& bloque) {
        vector<string> partes = UtilCSV::dividirPorSeparador(bloque, "::");
        string tipo = (partes.size() > 0 && !UtilCSV::limpiar(partes[0]).empty())
                          ? UtilCSV::desescaparSubcampo(partes[0])
                          : "asignatura";
        string etiqueta = (partes.size() > 1 && !UtilCSV::limpiar(partes[1]).empty())
                              ? UtilCSV::desescaparSubcampo(partes[1])
                              : "sin_etiqueta";

        RegistroEscolar reg(tipo, etiqueta);
        if (partes.size() > 2 && !partes[2].empty()) {
            vector<string> descs = UtilCSV::dividirPorSeparador(partes[2], "^^");
            for (const auto& d : descs) {
                reg.agregarDescripcion(UtilCSV::desescaparSubcampo(d));
            }
        }
        return reg;
    }

    void mostrar() const {
        cout << "[" << tipo << ": " << etiqueta;
        if (!descripciones.empty()) {
            cout << " -> ";
            for (size_t i = 0; i < descripciones.size(); ++i) {
                cout << "\"" << descripciones[i] << "\"";
                if (i + 1 < descripciones.size()) cout << " / ";
            }
        }
        cout << "]";
    }
};

// ==========================================
// 2. TIPO DE DATO ABSTRACTO ESCOLAR (ADT) - SRP
// ID + Nombre/Grupo + 3 calificaciones/valores
// + arreglo de registros escolares + puntero al arreglo
// ==========================================
class ElementoEscolarADT {
private:
    int id;
    string nombre;
    vector<int> calificaciones;
    vector<RegistroEscolar> registros;
    const vector<RegistroEscolar>* ptrRegistros;

    void sincronizarPuntero() {
        ptrRegistros = &registros;
    }

public:
    ElementoEscolarADT(int id,
                       string nombre,
                       vector<int> cals,
                       vector<RegistroEscolar> regs = {})
        : id(id),
          nombre(move(nombre)),
          calificaciones(move(cals)),
          registros(move(regs)),
          ptrRegistros(nullptr) {
        sincronizarPuntero();
    }

    ElementoEscolarADT(const ElementoEscolarADT& otro)
        : id(otro.id),
          nombre(otro.nombre),
          calificaciones(otro.calificaciones),
          registros(otro.registros),
          ptrRegistros(nullptr) {
        sincronizarPuntero();
    }

    ElementoEscolarADT& operator=(const ElementoEscolarADT& otro) {
        if (this != &otro) {
            id = otro.id;
            nombre = otro.nombre;
            calificaciones = otro.calificaciones;
            registros = otro.registros;
            sincronizarPuntero();
        }
        return *this;
    }

    int getId() const { return id; }
    const string& getNombre() const { return nombre; }
    const vector<int>& getCalificaciones() const { return calificaciones; }
    const vector<RegistroEscolar>& getRegistros() const { return registros; }

    const vector<RegistroEscolar>* getPunteroRegistros() const {
        return ptrRegistros;
    }

    void mostrarRegistrosIndirecto() const {
        cout << "   -> Detalles escolares (via puntero): [ ";
        if (ptrRegistros == nullptr || ptrRegistros->empty()) {
            cout << "sin registros";
        } else {
            for (size_t i = 0; i < ptrRegistros->size(); ++i) {
                (*ptrRegistros)[i].mostrar();
                if (i + 1 < ptrRegistros->size()) cout << ", ";
            }
        }
        cout << " ]\n";
    }

    // Columnas CSV: id,nombre,calificaciones,registros_escolares
    string aFilaCSV() const {
        string calsStr;
        for (size_t i = 0; i < calificaciones.size(); ++i) {
            calsStr += to_string(calificaciones[i]);
            if (i + 1 < calificaciones.size()) calsStr += ";";
        }

        string regsStr;
        if (ptrRegistros != nullptr) {
            for (size_t i = 0; i < ptrRegistros->size(); ++i) {
                regsStr += (*ptrRegistros)[i].aSubcadenaCSV();
                if (i + 1 < ptrRegistros->size()) regsStr += "||";
            }
        }

        return to_string(id) + "," +
               UtilCSV::escaparCampoCSV(nombre) + "," +
               UtilCSV::escaparCampoCSV(calsStr) + "," +
               UtilCSV::escaparCampoCSV(regsStr) + "\n";
    }
};

// ==========================================
// 3. INTERFAZ DE PERSISTENCIA - OCP / DIP
// ==========================================
class IPersistenciaEscuelaCSV {
public:
    virtual void escribir(const string& ruta, const vector<shared_ptr<ElementoEscolarADT>>& elementos) = 0;
    virtual vector<shared_ptr<ElementoEscolarADT>> leer(const string& ruta) = 0;
    virtual ~IPersistenciaEscuelaCSV() = default;
};

// ==========================================
// 4. IMPLEMENTACION CONCRETA - LSP / SRP
// ==========================================
class ManejadorEscuelaCSV : public IPersistenciaEscuelaCSV {
public:
    void escribir(const string& ruta, const vector<shared_ptr<ElementoEscolarADT>>& elementos) override {
        ofstream archivo(ruta);
        if (!archivo.is_open()) {
            cout << "\n[ERROR] No se pudo abrir el archivo CSV para escritura en: " << ruta << "\n";
            return;
        }

        archivo << "id,nombre,calificaciones,registros_escolares\n";
        for (const auto& elem : elementos) {
            archivo << elem->aFilaCSV();
        }

        archivo.close();
        cout << "\n[EXITO] Datos escolares guardados correctamente en CSV: " << ruta << "\n";
    }

    vector<shared_ptr<ElementoEscolarADT>> leer(const string& ruta) override {
        vector<shared_ptr<ElementoEscolarADT>> elementos;
        ifstream archivo(ruta);

        if (!archivo.is_open()) {
            cout << "\n[AVISO] No se encontro un archivo CSV previo en la ruta. Se iniciara vacio.\n";
            return elementos;
        }

        string linea;
        bool esPrimeraLinea = true;

        while (getline(archivo, linea)) {
            string limpia = UtilCSV::limpiar(linea);
            if (limpia.empty()) continue;

            if (esPrimeraLinea) {
                esPrimeraLinea = false;
                if (limpia.rfind("id,nombre,", 0) == 0) {
                    continue;
                }
            }

            vector<string> campos = UtilCSV::parsearLineaCSV(linea);
            if (campos.size() < 2) continue;

            int id = 0;
            if (!UtilCSV::parsearEnteroSeguro(campos[0], id)) {
                continue;
            }

            string nombre = campos[1];

            vector<int> cals;
            if (campos.size() >= 3 && !UtilCSV::limpiar(campos[2]).empty()) {
                vector<string> tokensCal = UtilCSV::dividirPorSeparador(campos[2], ";");
                for (const auto& tok : tokensCal) {
                    int val = 0;
                    if (UtilCSV::parsearEnteroSeguro(tok, val)) {
                        cals.push_back(val);
                    }
                }
            }

            vector<RegistroEscolar> regs;
            if (campos.size() >= 4 && !UtilCSV::limpiar(campos[3]).empty()) {
                vector<string> bloquesReg = UtilCSV::dividirPorSeparador(campos[3], "||");
                for (const auto& bloque : bloquesReg) {
                    if (!UtilCSV::limpiar(bloque).empty()) {
                        regs.push_back(RegistroEscolar::desdeSubcadenaCSV(bloque));
                    }
                }
            }

            elementos.push_back(
                make_shared<ElementoEscolarADT>(id, move(nombre), move(cals), move(regs))
            );
        }

        archivo.close();
        cout << "\n[EXITO] Datos escolares leidos y recuperados desde CSV: " << ruta << "\n";
        return elementos;
    }
};

// ==========================================
// 5. CLASE GESTORA DEL SISTEMA ESCOLAR (POO)
// ==========================================
class GestorEscuela {
private:
    vector<shared_ptr<ElementoEscolarADT>> coleccionDatos;
    unique_ptr<IPersistenciaEscuelaCSV> persistencia;

public:
    GestorEscuela(unique_ptr<IPersistenciaEscuelaCSV> pers) : persistencia(move(pers)) {}

    bool estaVacia() const {
        return coleccionDatos.empty();
    }

    size_t cantidadElementos() const {
        return coleccionDatos.size();
    }

    void agregarElemento(int id,
                         string nombre,
                         vector<int> cals,
                         vector<RegistroEscolar> regs) {
        coleccionDatos.push_back(
            make_shared<ElementoEscolarADT>(id, move(nombre), move(cals), move(regs))
        );
        cout << "\n[INFO] Registro escolar agregado exitosamente a la memoria RAM.\n";
    }

    bool editarElemento(size_t indice,
                        int id,
                        string nombre,
                        vector<int> cals,
                        vector<RegistroEscolar> regs) {
        if (indice >= coleccionDatos.size()) return false;
        coleccionDatos[indice] = make_shared<ElementoEscolarADT>(
            id, move(nombre), move(cals), move(regs)
        );
        cout << "\n[INFO] Registro escolar [" << (indice + 1) << "] actualizado en la memoria RAM.\n";
        return true;
    }

    bool eliminarElemento(size_t indice) {
        if (indice >= coleccionDatos.size()) return false;
        coleccionDatos.erase(coleccionDatos.begin() + static_cast<long>(indice));
        cout << "\n[INFO] Registro escolar [" << (indice + 1) << "] eliminado de la memoria RAM.\n";
        return true;
    }

    void guardarEnDisco(const string& ruta) {
        persistencia->escribir(ruta, coleccionDatos);
    }

    void cargarDesdeDisco(const string& ruta) {
        coleccionDatos = persistencia->leer(ruta);
    }

    void listarResumido() const {
        if (coleccionDatos.empty()) {
            cout << "\n[AVISO] No hay registros escolares en la memoria actualmente.\n";
            return;
        }
        cout << "\n--- REGISTROS ESCOLARES EN MEMORIA RAM ---\n";
        for (size_t i = 0; i < coleccionDatos.size(); ++i) {
            cout << (i + 1) << ". ID: " << coleccionDatos[i]->getId()
                 << " | Nombre/Grupo: " << coleccionDatos[i]->getNombre() << "\n";
        }
    }

    void mostrarEnConsola() const {
        if (coleccionDatos.empty()) {
            cout << "\n[AVISO] No hay registros escolares en la memoria actualmente.\n";
            return;
        }
        cout << "\n=======================================================================\n";
        cout << "                 REGISTROS ESCOLARES ACTUALES EN MEMORIA               \n";
        cout << "=======================================================================\n";
        for (size_t i = 0; i < coleccionDatos.size(); ++i) {
            const auto& elem = coleccionDatos[i];
            cout << "[" << (i + 1) << "] ID: " << elem->getId()
                 << " | Nombre/Grupo: " << elem->getNombre()
                 << " | Calificaciones/Valores: [ ";
            for (int c : elem->getCalificaciones()) {
                cout << c << " ";
            }
            cout << "]\n";
            elem->mostrarRegistrosIndirecto();
        }
        cout << "=======================================================================\n";
    }
};

namespace {
    void limpiarEntrada() {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }

    int leerEntero(const string& prompt) {
        int val;
        while (true) {
            cout << prompt;
            if (cin >> val) return val;
            limpiarEntrada();
            cout << "[ERROR] Ingresa un numero entero valido.\n";
        }
    }

    string leerPalabra(const string& prompt) {
        string tok;
        cout << prompt;
        cin >> tok;
        return tok;
    }

    string leerLinea(const string& prompt) {
        string linea;
        cout << prompt;
        getline(cin >> ws, linea);
        return linea;
    }

    bool capturarDatosEscolares(int& id,
                                string& nombre,
                                vector<int>& arreglo,
                                vector<RegistroEscolar>& registros) {
        int v1, v2, v3;
        id = leerEntero("Ingresa el ID (matricula o folio): ");
        nombre = leerPalabra("Ingresa el Nombre o Grupo (sin espacios): ");

        cout << "Ingresa 3 calificaciones o valores numericos (separados por espacio): ";
        cin >> v1 >> v2 >> v3;
        if (cin.fail()) {
            limpiarEntrada();
            cout << "\n[ERROR] Entrada invalida en los valores numericos.\n";
            return false;
        }
        arreglo = {v1, v2, v3};

        int cantRegs = leerEntero("Cuantos elementos escolares deseas agregar (alumno, asignatura, aula, equipo, etc.)?: ");
        if (cantRegs < 0) cantRegs = 0;
        registros.clear();

        for (int i = 0; i < cantRegs; ++i) {
            cout << "  --- Registro escolar [" << i + 1 << "] ---\n";
            string tipo = leerPalabra("    Tipo (ej. alumno, asignatura, aula, laboratorio): ");
            string etiqueta = leerLinea("    Nombre o clave del registro: ");
            RegistroEscolar reg(tipo, etiqueta);

            int cantDesc = leerEntero("    Cuantas descripciones deseas anadirle?: ");
            if (cantDesc < 0) cantDesc = 0;
            for (int d = 0; d < cantDesc; ++d) {
                string desc = leerLinea("      Descripcion [" + to_string(d + 1) + "]: ");
                reg.agregarDescripcion(desc);
            }
            registros.push_back(move(reg));
        }

        return true;
    }
}

// ==========================================
// 6. FUNCION PRINCIPAL CON MENU INTERACTIVO
// ==========================================
int main() {
    unique_ptr<IPersistenciaEscuelaCSV> servicioCSV = make_unique<ManejadorEscuelaCSV>();
    GestorEscuela sistema(move(servicioCSV));

    int opcion;
    string nombreArchivo = "escuela_adt.csv";

    do {
        cout << "\n=========================================\n";
        cout << "      MENU - SISTEMA ESCOLAR (CSV)       \n";
        cout << "=========================================\n";
        cout << "1. Agregar nuevo registro escolar (ADT)\n";
        cout << "2. Ver registros en memoria RAM\n";
        cout << "3. Guardar registros en archivo CSV (Disco)\n";
        cout << "4. Cargar registros desde archivo CSV (Disco)\n";
        cout << "5. Editar registro existente en memoria RAM\n";
        cout << "6. Eliminar registro existente en memoria RAM\n";
        cout << "7. Salir\n";
        opcion = leerEntero("Selecciona una opcion: ");

        switch (opcion) {
            case 1: {
                int id;
                string nombre;
                vector<int> arreglo;
                vector<RegistroEscolar> registros;
                if (capturarDatosEscolares(id, nombre, arreglo, registros)) {
                    sistema.agregarElemento(id, nombre, arreglo, move(registros));
                }
                break;
            }
            case 2:
                sistema.mostrarEnConsola();
                break;
            case 3:
                sistema.guardarEnDisco(nombreArchivo);
                break;
            case 4:
                sistema.cargarDesdeDisco(nombreArchivo);
                break;
            case 5: {
                if (sistema.estaVacia()) {
                    cout << "\n[AVISO] No hay registros en memoria RAM para editar.\n";
                    break;
                }
                sistema.listarResumido();
                int num = leerEntero("Selecciona el numero de registro a editar: ");
                if (num < 1 || static_cast<size_t>(num) > sistema.cantidadElementos()) {
                    cout << "\n[ERROR] Numero de registro fuera de rango.\n";
                    break;
                }
                int id;
                string nombre;
                vector<int> arreglo;
                vector<RegistroEscolar> registros;
                if (capturarDatosEscolares(id, nombre, arreglo, registros)) {
                    sistema.editarElemento(
                        static_cast<size_t>(num - 1), id, nombre, arreglo, move(registros)
                    );
                }
                break;
            }
            case 6: {
                if (sistema.estaVacia()) {
                    cout << "\n[AVISO] No hay registros en memoria RAM para eliminar.\n";
                    break;
                }
                sistema.listarResumido();
                int num = leerEntero("Selecciona el numero de registro a eliminar: ");
                if (num < 1 || static_cast<size_t>(num) > sistema.cantidadElementos()) {
                    cout << "\n[ERROR] Numero de registro fuera de rango.\n";
                    break;
                }
                sistema.eliminarElemento(static_cast<size_t>(num - 1));
                break;
            }
            case 7:
                cout << "\nSaliendo del programa. Hasta luego!\n";
                break;
            default:
                cout << "\n[ERROR] Opcion no valida. Intenta de nuevo.\n";
        }
    } while (opcion != 7);

    return 0;
}