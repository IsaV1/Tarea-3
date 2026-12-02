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
        getline(cin >> ws, mecanismo);

        if(!cin){
            cout<< "Entrada invalida"<<endl;
            return 1;
        }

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

        if (maximo <= 0 || maximo > tamaño * 1024 || maximo * 1024 < 1) { // verificar que el posible tamaño maximo no sea mas grande que el tamaño del disco
            //y que el tamaño sea mayor que 1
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

        if (minimo <= 0 || minimo > tamaño * 1024 || minimo > maximo || minimo * 1024 <1 ){//verificar que el minimo sea mayor a 1 junto a otras validaciones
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
    int eliminados = 0;
    int totalAccesos = 0;
    int consultas = 0;
    int tiempo = 0;

    cout<<"---- INICIO SIMULACION ---- "<<endl;


    //ASIGNACION CONTIGUA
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
        if(tiempo >= 30 && tiempo % 5 == 0 && !archivos.empty()){ //verificamos estar en un multiplo de 5 mayor que 30 y que no este vacio el vector
            //ACCESO

            int posAcceso = rand() % archivos.size(); //El mayor numero posible es el tamaño de archivos -1
            long direccionVirtual = rand() % archivos[posAcceso].bytes; //Generamos una posición logica aleatoria que sea valida

            long bloqueVirtual = direccionVirtual / bloqueBytes;
            long offset = direccionVirtual % bloqueBytes;

            long bloqueFisico = archivos[posAcceso].bloques[bloqueVirtual];
            long direccionFisica = bloqueFisico * bloqueBytes + offset;

            consultas++;
            totalAccesos++;

            cout<< "[t=" <<tiempo<<"s] acceso al archivo "<< archivos[posAcceso].id <<endl;
            cout<< "Direccion virtual: "<< direccionVirtual<< "bytes"<<endl;
            cout<< "Bloque fisico: "<<bloqueFisico<<endl;
            cout<< "Dirección fisica: "<<direccionFisica<<" bytes"<<endl;
            cout<< "Accesos necesarios: 1"<<endl; //siempre 1


            //ELIMINACION
            int posBorrar = rand() % archivos.size(); // El mayor numero posible es el tamaño de archivos - 1

            for(auto& i : archivos[posBorrar].bloques){ //accedemos a los bloques que estan en la posición a borrar del vector de archivos

                disco[i] = -1; //vaciamos 

            }

            cout << "[t=" << tiempo << "s] Archivo "<<archivos[posBorrar].id <<" eliminado"<< endl;
            //se imprime antes para evitar accesos erroneos

            archivos.erase(archivos.begin() + posBorrar); // eliminamos de manera dinamica el archivo
            eliminados++;

        }
    }

    cout<<"---- FINAL SIMULACION ---- "<<endl;
    cout<<"--- RESUMEN GENERAL --- "<<endl;
    cout<<"Archivos creados: "<< creados <<endl;
    cout<<"Archivos eliminados: "<<eliminados<<endl;
    cout<<"Cantidad de accesos: "<<totalAccesos<<endl;
    if(consultas >0){ //en caso de que la duración dure menos de 30s y hayan 0 consultas (division por 0)
        cout<<"Promedio de accesos: "<<totalAccesos / consultas <<endl;
    }else{
        cout<<"Promedio de accesos: 0"<<endl;
    }
    cout<<"Total de consultas: "<<consultas<<endl;

    return 0;
}