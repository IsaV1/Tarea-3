#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <unistd.h>
#include <climits>//para poder utilizar LONG_MAX y evitar desbordaminetos
#include <math.h>

using namespace std;

struct Archivo {
    int id;
    long bytes; //tamaño en bytes
    vector<int> bloques; //bloques del disco que usa
};

bool asignarArchivo(Archivo& archivo, vector<int>& disco, long bloqueBytes, string mecanismo){

    long cantBloques = disco.size();


    if(mecanismo == "1"){
        //ASIGNACION CONTINUA

        long necesarios = archivo.bytes / bloqueBytes + (archivo.bytes % bloqueBytes != 0); 
        //calculamos los bloques necesarios, sumando uno si sobran bytes, evitando desbordamientos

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
            return false;
        }

        for (long i = inicio; i < inicio + necesarios; i++) {
            disco[i] = archivo.id;
            archivo.bloques.push_back(i);
        }

        return true;

    }else if(mecanismo == "2"){
        //ASIGNACION ENLAZADA

        long capacidad = bloqueBytes - 4; //4 bytes reservados para el puntero
        // con 4 bytes para el puntero, se pueden llegar a representar 2^(4*8) direcciones

        if (capacidad <= 0){ //posible, ya que le restamos 4 bytes a la capacidad de cada bloque
           return false; 
        }

        long necesarios = archivo.bytes / capacidad + (archivo.bytes % capacidad != 0);
        //calculamos los bloques necesarios, sumando uno si sobran bytes, evitando desbordamientos

        //vamos buscando bloques libres, no es necesario que sean consecutivoos
        long asignados = 0;

        for( long i = 0; i < cantBloques; i++){//recorremos todos los bloques

            if(disco[i] == -1){//bloque libre

                archivo.bloques.push_back(i);
                asignados++;

            }

            if(asignados == necesarios){ //ya asignamos todos los bloques necesarios al disco
                break;
            }

        }

        if(asignados < necesarios){ //no se asignaron los suficientes bloques, por lo que no habia espacio suficiente

            return false;

        }

        //una vez verificado todo lo anterior, se procede a asignar los bloques al disco.
        for(auto& i : archivo.bloques){

            disco[i] = archivo.id;

        }

        return true;

    }else{
        //ASIGNACION INDEXADA

        long punterosPorIndice = bloqueBytes / 4; //tamaño de puntero 4 bytes, representa la cantidad maxima de punteros que caben en el bloque indice

        if(punterosPorIndice <= 0 ){

            return false;//no se pueden asignar punteros al bloque indice

        }

        long bloquesDatos = archivo.bytes / bloqueBytes + (archivo.bytes % bloqueBytes != 0);
        //bloques necesarios para contener el archivo (aproximado hacia arriba)
        long bloquesIndice = bloquesDatos / punterosPorIndice + (bloquesDatos % punterosPorIndice != 0);
        //bloques indice necesarios (aproximado hacia arriba)

        if(bloquesDatos > cantBloques - bloquesIndice){ //verificamos que los bloques necesarios a usar, no pasen la capacidad total del disco
            return false;
        }

        long bloquesNecesarios = bloquesDatos + bloquesIndice;
        
        long bloquesAsignados = 0;

        //recorremos el disco buscando bloques libres para asignarlos a los bloques de datos y bloques indice
        for(long i = 0; i< cantBloques; i++){

            if(disco[i] == -1 ){ //bloque libre

                archivo.bloques.push_back(i); //se seleccionan los bloques posibles a utilizar (no se asignan inmediatamente, ya que puede faltar espacio)
                bloquesAsignados++;

            }

            if(bloquesAsignados == bloquesNecesarios ){ //ya se asignaron todos los bloques

                break;

            }

        }

        if(bloquesAsignados < bloquesNecesarios ){ //falto espacio 

            return false;

        }

        //En caso de que existan bloques suficientes, se asignan ahora si al disco

        for(auto& i: archivo.bloques){

            disco[i] = archivo.id;

        }

        return true;

    }




    return false;
}            


void eliminarArchivo (vector<int>& disco, vector<Archivo>& archivos, int posBorrar){

    for(auto& i : archivos[posBorrar].bloques){ //accedemos a los bloques que estan en la posición a borrar del vector de archivos

        disco[i] = -1; //vaciamos 

    }

    archivos.erase(archivos.begin() + posBorrar); // eliminamos de manera dinamica el archivo

}


int accederArchivo(Archivo& archivo, long bloqueBytes, int tiempo, string mecanismo){

    long direccionVirtual = rand() % archivo.bytes; //Generamos una posición logica aleatoria que sea valida

    long capacidad = bloqueBytes;

    if(mecanismo == "2"){

        capacidad = bloqueBytes -4 ; //capacidad real con punteros de 4bytes

    }

    long bloqueVirtual = direccionVirtual / capacidad;
    long offset = direccionVirtual % capacidad;

    long bloqueFisico = archivo.bloques[bloqueVirtual];
    long direccionFisica = bloqueFisico * bloqueBytes + offset;

    int accesos = 1; //acceso inicial

    if(mecanismo == "2"){

        accesos = bloqueVirtual + 1;

    }else if (mecanismo == "3"){

        accesos = 2; //accesos minimos

    }

    cout<< "[t=" <<tiempo<<"s] acceso al archivo "<< archivo.id <<endl;
    cout<< "Direccion virtual: "<< direccionVirtual<< "bytes"<<endl;
    if(mecanismo == "3"){

        long bloquesDatos = archivo.bytes / bloqueBytes + (archivo.bytes % bloqueBytes != 0);
        long bloqueIndice = archivo.bloques[bloquesDatos + bloqueVirtual / (bloqueBytes / 4)] ;//bloque indice utilizado para acceder
        cout<<"Bloque indice utilizado: "<<bloqueIndice <<endl;

    }
    cout<< "Bloque fisico: "<<bloqueFisico<<endl;
    cout<< "Dirección fisica: "<<direccionFisica<<" bytes"<<endl;
    cout<< "Accesos necesarios: "<< accesos<<endl; //siempre 1 en contigua

    return accesos;
}

long calcularFragmentacion(vector<int>& disco, string mecanismo){

    if(mecanismo != "1"){ //recordar que asignación enlazada e indexada no tienen fragmentación externa
        return 0;
    }

    long bloquesLibres = 0;
    long bloquesLibresContiguos = 0;
    long mayorSecuenciaBloquesLibres = 0;

    for(auto& i : disco){

        if (i==-1){

            bloquesLibres++;
            bloquesLibresContiguos++;

            if(bloquesLibresContiguos > mayorSecuenciaBloquesLibres){

                mayorSecuenciaBloquesLibres = bloquesLibresContiguos; // guardamos la mayor secuencia de bloques libres

            }

        }else{

            bloquesLibresContiguos = 0; //volvemos a contar desde 0

        }

    
    }

    return bloquesLibres - mayorSecuenciaBloquesLibres;

}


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
        cin>> mecanismo;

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

        cout << "Ingrese tamaño maximo de un archivo (En KB)" << endl;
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

        string sobrante;
        getline(cin, sobrante); //Como es la ultima entrada del usuario, es necesario verificar que no queden datos basura en la entrada


        if(sobrante != ""){ //es necesario ingresar el numero sin ningun espacio extra
            cout << "Entrada invalida." << endl;
            return 1;
        }

        if (minimo <= 0 || minimo > tamaño * 1024 || minimo > maximo || minimo * 1024 <1 ){//verificar que el minimo sea mayor a 1 junto a otras validaciones
            cout << "Tamaño minimo invalido, ingrese nuevamente." << endl;
            continue;
        }

        break;
    }


    if(tamaño * 1024 * 1024 > LONG_MAX || bloque * 1024 > LONG_MAX){ //tamaño maximo de bytes para los bloques y disco para evitar desbordamientos

        cout << "El tamaño ingresado supera el limite permitido." << endl;
        return 1;

    }



    long tamañoBytes = tamaño * 1024 * 1024;
    long bloqueBytes = bloque * 1024;
    //internamente, todos los valores se mantendran en bytes

    if (tamañoBytes <= 0 || bloqueBytes <= 0) { //para evitar que las aproximaciones den valor == 0
        cout << "Tamaño demasiado pequeño." << endl;
        return 1;
    }


    long minimoBytes = ceil(minimo * 1024);
    long maximoBytes = floor(maximo * 1024);

    if(minimoBytes > maximoBytes){

        cout<<"No existen tamaños enteros de archivo dentro del rango ingresado."<<endl;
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

    //contadores
    int siguienteId = 0;
    int creados = 0;
    int eliminados = 0;
    int totalAccesos = 0;
    int consultas = 0;
    int tiempo = 0;
    int fragmentacion = 0;

    cout<<"---- INICIO SIMULACION ---- "<<endl;
    while (true) {
        sleep(1);
        tiempo++;

        if (tiempo % 2 == 0) {
            //cada 2 segundos se crea un archivo
            long bytes = minimoBytes + (long)((maximoBytes - minimoBytes) * ((long double)rand() / RAND_MAX));
                                                                            //antes se uso float, pero puede ocurrir un error de precision


            Archivo archivo;
            archivo.id = siguienteId;
            archivo.bytes = bytes;

            if (!asignarArchivo(archivo, disco, bloqueBytes, mecanismo)) {

                long bloquesLibres = 0;

                for(auto& i: disco){

                    if(i==-1){

                        bloquesLibres++;

                    }

                }

                if(mecanismo == "1" && bloquesLibres >= bytes / bloqueBytes + (bytes % bloqueBytes != 0)){

                    cout<<"No es posible asignar el nuevo archivo debido a la fragmentación externa. Fin de la simulacion."<<endl;

                }else{

                    cout << "No hay espacio para el archivo de " << bytes << " bytes. Fin de la simulacion." << endl;                

                }

                break;
            }

            siguienteId++;
            archivos.push_back(archivo);
            creados++;
            fragmentacion = calcularFragmentacion(disco, mecanismo); //calculamos la fragmentacion

            cout << "[t=" << tiempo << "s] Archivo " << archivo.id <<
            " creado: " << bytes << " bytes, bloques ";

            long bloquesDatos = archivo.bytes / bloqueBytes + (archivo.bytes % bloqueBytes != 0);

            for(int i = 0; i < (int)archivo.bloques.size(); i++ ){

                if(mecanismo == "3" && i==bloquesDatos){//imprimir los bloques indices cuando se use asignacion indexada

                    cout<<", Bloques indice: ";

                }

                cout<< archivo.bloques[i] << " ";

            }

            cout << endl;
        }

        //sigue eliminacion y acceso (cada 5 s desde t >= 30)

        if(tiempo >= 30 && tiempo % 5 == 0 && !archivos.empty()){

            //ELIMINACION
            int posBorrar = rand() % archivos.size();

            cout << "[t=" << tiempo << "s] Archivo " << archivos[posBorrar].id << " eliminado" << endl;

            eliminarArchivo(disco, archivos, posBorrar);
            eliminados++;

            fragmentacion = calcularFragmentacion(disco, mecanismo);

            //ACCESO
            if(!archivos.empty()){

                int posAcceso = rand() % archivos.size();

                totalAccesos += accederArchivo(archivos[posAcceso], bloqueBytes, tiempo, mecanismo);

                consultas++;
            }
        }
    }

    long bloquesOcupados = 0;

    for(auto& i : disco){ //buscamos los bloques ocupados en el disco

        if(i != -1){

            bloquesOcupados++;

        }

    }

    long bloquesLibres = cantBloques - bloquesOcupados;
    float porcentajeUtilizacion = (float)bloquesOcupados / cantBloques * 100;

    cout<<"---- FINAL SIMULACION ---- "<<endl;
    cout<<"--- RESUMEN GENERAL --- "<<endl;
    cout<<"Archivos creados: "<< creados <<endl;
    cout<<"Archivos eliminados: "<<eliminados<<endl;
    cout<<"Cantidad de accesos: "<<totalAccesos<<endl;
    if(consultas >0){ //en caso de que la duración dure menos de 30s y hayan 0 consultas (division por 0)
        cout<<"Promedio de accesos: "<<(float)totalAccesos / consultas <<endl;
    }else{
        cout<<"Promedio de accesos: 0"<<endl;
    }
    cout<<"Total de consultas: "<<consultas<<endl;
    if(mecanismo == "1"){
        cout<< "Fragmentación externa del disco: "<<fragmentacion<< " bloques, "<<fragmentacion * bloqueBytes<<"bytes"<<endl;
    }else{
        cout<< "No existe fragmentacion externa."<<endl;
    }
    cout<<"Bloques ocupados: "<<bloquesOcupados<<endl;
    cout<<"Bloques libres: "<<bloquesLibres<<endl;
    cout<<"Porcentaje de utilización del disco: " <<porcentajeUtilizacion<<"%"<<endl;

    return 0;
}