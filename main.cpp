#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <unistd.h>

using namespace std;

struct Archivo {
    int id;
    long bytes; //tamaño en bytes
    vector<int> bloques; //bloques del disco que usa
};

int main() {

    long double tamaño = 0;

    while (true) {

        cout << "Ingresar tamaño del disco (En MB)" << endl;
        cin >> tamaño;

        if (!cin) { // verificar entradas de texto
            cout << "Entrada no numerica." << endl;
            return 1;
        } else if (tamaño <= 0) {
            cout << "Tamaño invalido, ingrese nuevamente." << endl;
            continue;
        }

        break;
    }

    long double bloque = 0;

    while (true) {

        cout << "Ingresar tamaño del bloque (En KB)" << endl;
        cin >> bloque;

        if (!cin) { // verificar entradas de texto
            cout << "Entrada no numerica." << endl;
            return 1;
        } else if (bloque <= 0 || bloque > tamaño * 1024) { // Verifiamos que el tamaño del bloque no sea mayor al tamaño del disco
            cout << "Tamaño de bloque invalido, ingrese nuevamente." << endl;
            continue;
        }

        break;
    }

    string mecanismo;

    while (true) {

        cout << "Ingrese metodo de asignacion. 1 para contigua, 2 para enlazada y 3 para indexada" << endl;
        cin >> mecanismo;

        if (mecanismo != "1" && mecanismo != "2" && mecanismo != "3") { // verificamos que se haya ingresado un numero entero del 1 al 3
            cout << "Valor invalido, ingrese nuevamente." << endl;
            continue;
        }

        if (mecanismo == "1") {
            cout << "Asignacion contigua seleccionada." << endl;
        } else if (mecanismo == "2") {
            cout << "Asignacion enlazada seleccionada." << endl;
        } else {
            cout << "Asignación indexada seleccionada." << endl;
        }

        break;
    }

    long double maximo = 0;
    long double minimo = 0;

    while (true) {

        cout << "Ingrese tamaño  maximo de un archivo (En KB)" << endl;
        cin >> maximo;

        if (!cin) {
            cout << "Entrada no numerica." << endl;
            return 1;
        }

        if (maximo <= 0 || maximo > tamaño * 1024) { // verificar que el posible tamaño maximo no sea mas grande que el tamaño del disco
            cout << "Tamaño maximo invalido, ingrese nuevamente." << endl;
            continue;
        }

        break;
    }

    while (true) {

        cout << "Ingrese tamaño minimo de un archivo (En KB)" << endl;
        cin >> minimo;

        if (!cin) {
            cout << "Entrada no numerica." << endl;
            return 1;
        }

        if (minimo <= 0 || minimo > tamaño * 1024 || minimo > maximo) {
            cout << "Tamaño minimo invalido, ingrese nuevamente." << endl;
            continue;
        }

        break;
    }

    long tamañoBytes = tamaño * 1024 * 1024;
    long bloqueBytes = bloque * 1024;
    //internamente, todos los valores se mantendran en bytes

    if (tamañoBytes <= 0 || bloqueBytes <= 0) { //para evitar que las aproximaciones den valor == 0
        cout << "Tamaño demasiado pequeño." << endl;
        return 1;
    }

    long cantBloques = tamañoBytes / bloqueBytes;
    long sobrante = tamañoBytes % bloqueBytes;
    //se aproximaran decimales de manera truncada(floor) para mayor conveniencia. (Se hace por su cuenta)

    cout << "---- RESUMEN DEL ALMACENACMIENTO ---- " << endl;
    cout << "Tamaño del disco: " << tamaño << "MB" << endl;
    cout << "Tamaño del bloque: " << bloque << "KB" << endl;
    cout << "Cantidad de bloques: " << cantBloques << endl;
    cout << "Espacio sobrante: " << sobrante << " bytes" << endl;
    cout << "Tamaño de archivo mas grande posible: " << maximo << "KB" << endl;
    cout << "Tamaño de archivo mas pequeño posible: " << minimo << "KB" << endl;

    vector<int> disco(cantBloques, -1); // se instancia un vector que tendra una cantidad de: cantBloques, y que almacenan el valor -1
    srand(time(NULL));
    vector<Archivo> archivos; //archivos que existen actualmente en el disco
    int siguienteId = 0;
    int creados = 0;
    int tiempo = 0;

    while (true) {
        sleep(1);
        tiempo++;

        if (tiempo % 2 == 0) {
            //cada 2 segundos se crea un archivo
            long bytes = (minimo + (maximo - minimo) * rand() / RAND_MAX) * 1024;
            long necesarios = (bytes + bloqueBytes - 1) / bloqueBytes; // bloques de datos (redondeo hacia arriba)

            //se busca el primer tramo de bloques libres seguidos
            long inicio = -1;
            long libres = 0;
            for (long i = 0; i < cantBloques; i++) {
                if (disco[i] == -1) {
                    libres++;
                } else {
                    libres = 0;
                }
                if (libres == necesarios) {
                    inicio = i - necesarios + 1;
                    break;
                }
            }

            if (inicio == -1) {
                cout << "No hay espacio para el archivo de " << bytes << " bytes. Fin de la simulacion." << endl;
                break;
            }

            Archivo archivo;
            archivo.id = siguienteId++;
            archivo.bytes = bytes;
            for (long i = inicio; i < inicio + necesarios; i++) {
                disco[i] = archivo.id;
                archivo.bloques.push_back(i);
            }
            archivos.push_back(archivo);
            creados++;

            cout << "[t=" << tiempo << "s] Archivo " << archivo.id <<
             " creado: " << bytes << " bytes, bloques " << inicio <<
              " a " << inicio + necesarios - 1 << endl;
        }

        //sigue eliminacion y acceso (cada 5 s desde t >= 30)
    }
    return 0;
}