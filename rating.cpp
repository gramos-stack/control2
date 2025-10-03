#include "SistemasDeRatings.h" //Importamos el controlador de la logica

// 2. Funcion Secundaria que muestra opciones al usuario
string pedirOpcion() {
    string opcion;
    cout << "Seleccione una opción (1, 2, 3 o 'salir'): ";
    cin >> opcion;
    return opcion;
}

int main() {
    SistemasDeRatings sistema;

    // 1. Cargar archivo de ratings 1 error
    if (!sistema.cargarArchivo("ratings.tsv")) {
        cout << "No se pudo cargar el archivo de calificaciones.\n";
        return 1;
    }

    // Menú principal
    while (true) {
        cout << "\n=============================\n";
        cout << "      SISTEMA DE RATINGS     \n";
        cout << "=============================\n";
        cout << "1. Ver Calificación Promedio de una Película\n";
        cout << "2. Ver Calificación Promedio de un Usuario\n";
        cout << "3. Salir\n";

        string opcion = pedirOpcion();

        // Permitir salir con palabra "salir"
        if (opcion == "3" || opcion == "salir" || opcion == "SALIR") {
            cout << "¡Gracias por usar el sistema!\n";
            break;
        }

        if (opcion == "1") {
            cout << "\n--- PROMEDIO DE PELÍCULA ---\n";
            int idPelicula;
            cout << "Ingrese ID de la película [0.." 
                 << sistema.totalPeliculas() - 1 << "]: ";
            cin >> idPelicula;

            int cantidadVotos;
            double promedio = sistema.promedioDePelicula(idPelicula, cantidadVotos);

            if (cantidadVotos == 0)
                cout << "La película " << idPelicula << " no tiene calificaciones.\n";
            else
                cout << "Película " << idPelicula
                     << " | Promedio = " << fixed << setprecision(5) << promedio
                     << " | Votos = " << cantidadVotos << "\n";
        }

        else if (opcion == "2") {
            cout << "\n--- PROMEDIO DE USUARIO ---\n";
            int idUsuario;
            cout << "Ingrese ID del usuario [0.." 
                 << sistema.totalUsuarios() - 1 << "]: ";
            cin >> idUsuario;

            int cantidadVotos;
            double promedio = sistema.promedioDeUsuario(idUsuario, cantidadVotos);

            if (cantidadVotos == 0)
                cout << "El usuario " << idUsuario << " no ha calificado películas.\n";
            else
                cout << "Usuario " << idUsuario
                     << " | Promedio = " << fixed << setprecision(5) << promedio
                     << " | Películas calificadas = " << cantidadVotos << "\n";
        }

        else {
            cout << "Opción inválida, intente de nuevo.\n";
        }
    }

    return 0;
}