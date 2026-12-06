# Tercer Departamental - Abstracción y Uso de Datos

[![Lenguaje](https://img.shields.io/badge/lenguaje-C%2B%2B-blue.svg)](https://isocpp.org/)
[![Formato](https://img.shields.io/badge/persistencia-TXT%20%7C%20XML%20%7C%20JSON%20%7C%20CSV-orange.svg)](#2-prácticas-implementadas)

## Índice

1. [Desarrollo](#1-desarrollo)
2. [Prácticas implementadas](#2-prácticas-implementadas)
3. [Compilación y ejecución](#3-compilación-y-ejecución)
4. [Conclusiones](#4-conclusiones)
5. [Referencias](#5-referencias)

## 1. Desarrollo

Este repositorio contiene siete programas independientes desarrollados para el Tercer Departamental de **Abstracción y Uso de Datos**. Cada archivo incluye su propia función `main` y presenta un menú interactivo desde consola.

Los ejercicios incluyen tipos de dato abstracto, persistencia en disco y estructuras de datos como grafos, digrafos y un árbol binario de búsqueda.

### Objetivos

- Diseñar tipos de dato abstracto con datos simples y compuestos.
- Separar la lógica de cada programa de su mecanismo de persistencia.
- Leer y escribir información en TXT, XML, JSON y CSV.
- Implementar grafos y digrafos con recorridos y rutas.
- Construir y manipular un árbol binario de búsqueda.
- Aplicar principios de diseño como SRP, OCP, LSP y DIP.

### Organización del proyecto

```text
parcial3/
├── Practica_1.cpp       # ADT escolar con XML
├── Practica_2.cpp       # ADT de frutería con TXT
├── Practica_3.cpp       # ADT de viajes con JSON
├── practica5_gr.cpp     # Grafos con JSON
├── Practica6_Di.cpp     # Digrafos con JSON
├── Practica7_Ar.cpp     # Árbol binario de búsqueda con JSON
└── Practica_11.cpp      # ADT escolar con CSV
```

## 2. Prácticas implementadas

| Práctica | Tema | Archivo | Persistencia |
| --- | --- | --- | --- |
| 1 | Sistema escolar mediante ADT | [Practica_1.cpp](Practica_1.cpp) | XML |
| 2 | Inventario de frutería mediante ADT | [Practica_2.cpp](Practica_2.cpp) | TXT |
| 3 | Itinerarios de viajes mediante ADT | [Practica_3.cpp](Practica_3.cpp) | JSON |
| 5 | Gestión de grafos y paths | [practica5_gr.cpp](practica5_gr.cpp) | JSON |
| 6 | Gestión de digrafos y paths | [Practica6_Di.cpp](Practica6_Di.cpp) | JSON |
| 7 | Árbol binario de búsqueda | [Practica7_Ar.cpp](Practica7_Ar.cpp) | JSON |
| 11 | Sistema escolar mediante ADT | [Practica_11.cpp](Practica_11.cpp) | CSV |

### 2.1 Tipos de dato abstracto y persistencia

- **Práctica 1:** administra registros escolares con ID, nombre, tres valores numéricos y registros descriptivos guardados en `escuela_adt.xml`.
- **Práctica 2:** administra frutas o productos con ID, nombre, descripción, arreglos simples y elementos complejos. Guarda la información en `fruteria_adt.txt`.
- **Práctica 3:** administra viajes o itinerarios con ID, destino, valores simples y elementos complejos. Guarda la información en `viajes_adt.json`.
- **Práctica 11:** administra información escolar con ID, nombre, tres valores y registros descriptivos. Guarda la información en `escuela_adt.csv`.

Todos estos programas permiten agregar, consultar, editar y eliminar elementos almacenados en memoria RAM, además de guardar y cargar los datos desde disco.

### 2.2 Grafos

La práctica 5 permite crear varios grafos y seleccionar uno como activo. Cada grafo contiene:

- Vértices con identificador y etiqueta.
- Tramos con nodos inicial y final, etiqueta, tiempo y costo.
- Una lista `path` con nodos seleccionados.
- Operaciones BFS y búsqueda de rutas por número de tramos, tiempo o costo.

La información se guarda y carga mediante JSON. Los nombres o rutas de archivos son solicitados desde el menú.

### 2.3 Digrafos

La práctica 6 permite crear varios digrafos y seleccionar uno como activo. Cada digrafo contiene:

- Vértices únicos en el conjunto `V`.
- Arcos dirigidos con nodo inicial, nodo final, etiqueta, tiempo y costo.
- Una lista enlazada `path` que almacena arcos seleccionados o calculados.
- Operaciones para agregar, editar y eliminar digrafos, vértices y arcos.
- Cálculo de la ruta más corta mediante el algoritmo de Dijkstra.

Dijkstra admite optimizar la ruta dirigida entre un vértice origen y uno destino por:

- **Tiempo:** suma acumulada del campo `tiempo` de los arcos.
- **Costo:** suma acumulada del campo `cost` de los arcos.

El resultado puede mostrarse solamente en consola o guardarse en `path`, reemplazando la ruta previamente almacenada. La información se conserva en el archivo JSON `digrafos_cuaderno.json`, con los datos de los digrafos, sus vértices, arcos y rutas en `path`.

El menú ofrece 11 opciones: gestión de varios digrafos, selección del digrafo activo, edición y eliminación en memoria, persistencia JSON y cálculo de rutas dirigidas por Dijkstra.

### 2.4 Árbol binario de búsqueda

La práctica 7 permite construir un árbol binario de búsqueda con las siguientes operaciones:

- Insertar y eliminar nodos sin permitir valores duplicados.
- Buscar un nodo dentro del árbol.
- Mostrar recorridos inorden, preorden y postorden.
- Guardar los valores en JSON en recorrido preorden.
- Cargar los valores desde un archivo JSON indicado por el usuario.

## 3. Compilación y ejecución

Requisitos:

- Windows con PowerShell o terminal compatible.
- Compilador `g++` compatible con C++11 o posterior.

Desde la carpeta del repositorio, compile una práctica a la vez:

```powershell
g++ Practica_1.cpp -o practica1.exe
g++ Practica_2.cpp -o practica2.exe
g++ Practica_3.cpp -o practica3.exe
g++ practica5_gr.cpp -o practica5.exe
g++ Practica6_Di.cpp -o practica6.exe
g++ Practica7_Ar.cpp -o practica7.exe
g++ Practica_11.cpp -o practica11.exe
```

Ejecutar:

```powershell
.\practica1.exe
.\practica2.exe
.\practica3.exe
.\practica5.exe
.\practica6.exe
.\practica7.exe
.\practica11.exe
```

Los archivos de datos se crean o buscan en el directorio desde el cual se ejecuta el programa. Al abrir una terminal en otra ubicación, utilice rutas absolutas o vuelva a ubicarse en la carpeta del proyecto.

## 4. Conclusiones

El desarrollo de las prácticas permitió integrar abstracción, programación orientada a objetos y estructuras de datos en aplicaciones independientes. La persistencia separada del núcleo de cada programa facilita conservar y recuperar información sin depender de una única representación.

Las prácticas de grafos y digrafos aplicaron recorridos y rutas, mientras que la práctica 7 reforzó las operaciones de inserción, búsqueda, eliminación y recorridos de un árbol binario de búsqueda.

## 5. Referencias

- [Practica_1.cpp](Practica_1.cpp): ADT escolar y persistencia XML.
- [Practica_2.cpp](Practica_2.cpp): ADT de frutería y persistencia TXT.
- [Practica_3.cpp](Practica_3.cpp): ADT de viajes y persistencia JSON.
- [practica5_gr.cpp](practica5_gr.cpp): grafos y rutas.
- [Practica6_Di.cpp](Practica6_Di.cpp): digrafos y rutas dirigidas.
- [Practica7_Ar.cpp](Practica7_Ar.cpp): árbol binario de búsqueda y JSON.
- [Practica_11.cpp](Practica_11.cpp): ADT escolar y persistencia CSV.
- Bibliotecas estándar de C++ para entrada/salida, archivos, cadenas, contenedores y memoria.

Repositorio académico: https://github.com/LoSinOficio/3er_Departamental.git
