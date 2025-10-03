#ifndef SISTEMASDERATINGS_H
#define SISTEMASDERATINGS_H

#include <iostream>
#include <fstream>   // para leer el archivo TSV
#include <sstream>   // para separar datos de cada línea
#include <iomanip>   // para dar formato a los decimales
using namespace std;

class SistemasDeRatings {
private:
    // Constantes del sistema (número de usuarios y películas)
    static const int TOTAL_USUARIOS = 610;
    static const int TOTAL_PELICULAS = 9724;

    // Matriz dinámica 2D donde se guardan las calificaciones
    // filas = usuarios, columnas = películas
    double **matrizCalificaciones;

public:
    // ======================
    // CONSTRUCTOR
    // ======================
    // Se ejecuta automáticamente al crear un objeto de la clase.
    // Crea la matriz 610 x 9724 e inicializa todos los valores en 0.0
    SistemasDeRatings() {
        matrizCalificaciones = new double*[TOTAL_USUARIOS];
        for (int usuario = 0; usuario < TOTAL_USUARIOS; usuario++) {
            matrizCalificaciones[usuario] = new double[TOTAL_PELICULAS];
            for (int pelicula = 0; pelicula < TOTAL_PELICULAS; pelicula++) {
                matrizCalificaciones[usuario][pelicula] = 0.0; // ningún usuario calificó todavía
            }
        }
    }

    // ======================
    // DESTRUCTOR
    // ======================
    // Se ejecuta automáticamente cuando el objeto deja de existir.
    // Libera la memoria que se reservó con "new".
    ~SistemasDeRatings() {
        for (int usuario = 0; usuario < TOTAL_USUARIOS; usuario++) {
            delete[] matrizCalificaciones[usuario]; // liberar cada fila
        }
        delete[] matrizCalificaciones; // liberar el arreglo de filas
    }

    // ======================
    // CARGAR ARCHIVO
    // ======================
    // Lee el archivo "ratings.tsv" línea por línea.
    // Cada línea contiene: userId, movieId, rating
    // Guarda cada calificación en la posición correspondiente de la matriz.
    bool cargarArchivo(const string &nombreArchivo) {
        ifstream archivo(nombreArchivo); // abrir archivo
        if (!archivo.is_open()) { // verificar que se abrió bien
            cerr << "Error: no se pudo abrir el archivo " << nombreArchivo << endl;
            return false;
        }

        string linea;
        getline(archivo, linea); // ignorar la primera línea (encabezado)

        // Leer todas las líneas del archivo
        while (getline(archivo, linea)) {
            if (linea.empty()) continue; // saltar líneas vacías

            stringstream ss(linea); // objeto para "partir" la línea
            int idUsuario, idPelicula;
            double calificacion;

            // Extraer los 3 valores de la línea
            if (ss >> idUsuario >> idPelicula >> calificacion) {
                // Guardar la calificación en la matriz
                matrizCalificaciones[idUsuario][idPelicula] = calificacion;
            }
        }

        archivo.close(); // cerrar archivo
        return true;
    }

    // ======================
    // PROMEDIO DE UNA PELÍCULA
    // ======================
    // Calcula el promedio de las calificaciones que recibió una película.
    // Parámetros:
    //   idPelicula -> ID de la película
    //   cantidadVotos -> (referencia) devuelve cuántos usuarios votaron
    double promedioDePelicula(int idPelicula, int &cantidadVotos) {
        double suma = 0.0;
        cantidadVotos = 0;

        // Recorremos todos los usuarios para esa película
        for (int usuario = 0; usuario < TOTAL_USUARIOS; usuario++) {
            double nota = matrizCalificaciones[usuario][idPelicula];
            if (nota != 0.0) { // solo contar si el usuario realmente calificó
                suma += nota;
                cantidadVotos++;
            }
        }
        // Si hubo votos, devolver promedio; si no, devolver 0.0
        return (cantidadVotos > 0) ? (suma / cantidadVotos) : 0.0;
    }

    // ======================
    // PROMEDIO DE UN USUARIO
    // ======================
    // Calcula el promedio de las calificaciones que un usuario dio a películas.
    // Parámetros:
    //   idUsuario -> ID del usuario
    //   cantidadVotos -> (referencia) devuelve cuántas películas calificó
    double promedioDeUsuario(int idUsuario, int &cantidadVotos) {
        double suma = 0.0;
        cantidadVotos = 0;

        // Recorremos todas las películas de ese usuario
        for (int pelicula = 0; pelicula < TOTAL_PELICULAS; pelicula++) {
            double nota = matrizCalificaciones[idUsuario][pelicula];
            if (nota != 0.0) {
                suma += nota;
                cantidadVotos++;
            }
        }
        // Si calificó alguna película, devolver promedio; si no, 0.0
        return (cantidadVotos > 0) ? (suma / cantidadVotos) : 0.0;
    }

    // ======================
    // GETTERS (para acceder a constantes privadas)
    // ======================
    int totalUsuarios() const { return TOTAL_USUARIOS; }
    int totalPeliculas() const { return TOTAL_PELICULAS; }
};

#endif