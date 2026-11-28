#include <iostream>
#include <vector>

using namespace std;

int main()
{

    long double tamaño = 0;

    while (true)
    {

        cout << "Ingresar tamaño del disco (En MB)" << endl;
        cin >> tamaño;

        if (!cin)
        { // verificar entradas de texto

            cout << "Entrada no numerica." << endl;
            return 1;
        }
        else if (tamaño <= 0)
        {

            cout << "Tamaño invalido, ingrese nuevamente." << endl;
            continue;
        }

        break;
    }

    long double bloque = 0;

    while (true)
    {

        cout << "Ingresar tamaño del bloque (En KB)" << endl;
        cin >> bloque;

        if (!cin)
        { // verificar entradas de texto

            cout << "Entrada no numerica." << endl;
            return 1;
        }
        else if (bloque <= 0 || bloque > tamaño * 1024)
        { // Verifiamos que el tamaño del bloque no sea mayor al tamaño del disco

            cout << "Tamaño de bloque invalido, ingrese nuevamente." << endl;
            continue;
        }

        break;
    }

    string mecanismo;

    while (true)
    {

        cout << "Ingrese metodo de asignacion. 1 para contigua, 2 para enlazada y 3 para indexada" << endl;
        cin >> mecanismo;

        if (mecanismo != "1" && mecanismo != "2" && mecanismo != "3")
        { // verificamos que se haya ingresado un numero entero del 1 al 3

            cout << "Valor invalido, ingrese nuevamente." << endl;
            continue;
        }

        if (mecanismo == "1")
        {

            cout << "Asignacion contigua seleccionada." << endl;
        }
        else if (mecanismo == "2")
        {

            cout << "Asignacion enlazada seleccionada." << endl;
        }
        else
        {

            cout << "Asignación indexada seleccionada." << endl;
        }

        break;
    }

    long double maximo = 0;
    long double minimo = 0;

    while (true)
    {

        cout << "Ingrese tamaño  maximo de un archivo (En KB)" << endl;
        cin >> maximo;

        if (!cin)
        {

            cout << "Entrada no numerica." << endl;
            return 1;
        }

        if (maximo <= 0 || maximo > tamaño * 1024)
        { // verificar que el posible tamaño maximo no sea mas grande que el tamaño del disco

            cout << "Tamaño maximo invalido, ingrese nuevamente." << endl;
            continue;
        }

        break;
    }

    while (true)
    {

        cout << "Ingrese tamaño minimo de un archivo (En KB)" << endl;
        cin >> minimo;

        if (!cin)
        {

            cout << "Entrada no numerica." << endl;
            return 1;
        }

        if (minimo <= 0 || minimo > tamaño * 1024 || minimo > maximo)
        {

            cout << "Tamaño minimo invalido, ingrese nuevamente." << endl;
            continue;
        }

        break;
    }

    long tamañoBytes = tamaño * 1024 * 1024;
    long bloqueBytes = bloque * 1024;
    //internamente, todos los valores se mantendran en bytes

    if(tamañoBytes <= 0 || bloqueBytes <= 0){ //para evitar que las aproximaciones den valor == 0

        cout<<"Tamaño demasiado pequeño."<<endl;
        return 1;

    }

    long cantBloques = tamañoBytes / bloqueBytes;
    long sobrante = tamañoBytes % bloqueBytes;
    //se aproximaran decimales de manera truncada(floor) para mayor conveniencia. (Se hace por su cuenta)

    cout << "---- RESUMEN DEL ALMACENACMIENTO ---- " << endl;
    cout << "Tamaño del disco: " << tamaño << "MB" << endl;
    cout << "Tamaño del bloque: " << bloque << "KB" << endl;
    cout << "Cantidad de bloques: " << cantBloques << endl;
    cout << "Espacio sobrante: " << sobrante << " bytes"<< endl;
    cout << "Tamaño de archivo mas grande posible: " << maximo << "KB" << endl;
    cout << "Tamaño de archivo mas pequeño posible: " << minimo << "KB" << endl;

    vector<int> disco(cantBloques, -1); // se instancia un vector que tendra una cantidad de: cantBloques, y que almacenan el valor -1

    return 0;
}