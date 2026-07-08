// Funciones por orden de aparicion en el codigo
#include <iostream>
#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include "funciones.h"

using namespace std;

//

void pausar()

{
    cout << "\nPresione Enter para continuar...";
    if (cin.peek() == '\n')
        cin.ignore();
    cin.get();
}

bool Invalido()
{
    if (cin.fail())
    {
        cin.clear(); // Limpia el estado de error de cin
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Descarta lo que el usuario escribió
        cout << "\nEntrada invalida! Por favor, ingresa un numero entero.\n";
        pausar(); // Reutiliza tu función pausar para que el usuario lea el error
        return true; // Retorna true indicando que SÍ hubo un error
    }
    return false; // Retorna false si el usuario ingresó un número bien
}

int GenerarMenu()
{
    int opcion;

    do
    {

        cout << endl<< endl;
        cout << "=====================\n";
        cout << "         MENU       \n";
        cout << "=====================\n";
        cout << "1. Nueva partida\n";
        cout << "2. Cargar partida\n";
        cout << "3. Salir\n";
        cout << "=====================\n";
        cout << "Para continuar seleccione una opcion: ";
        cin >> opcion;

        if (Invalido())
        {
            opcion = 0;
            continue;
        }

        else if (opcion < 1 || opcion > 3)
        {
            cout << "\nOpcion invalida. Intenta nuevamente. \n" << endl;
        }

    } while (opcion < 1 || opcion > 3);

    return opcion;
}

string ListaPokemon[12] = {"Blastoise", "Gyarados", "Vaporeon", "Charizard", "Arcanine", "Flareon", "Venusaur", "Sceptile", "Leafeon", "Raichu", "Ampharos", "Jolteon"};
int VidaPokemones[12] = {79, 95, 130, 78, 90, 65, 80, 70, 65, 60, 90, 65};
int TotalPokemon = 12;

void SeleccionEquipo(string NombreJugador, int EquipoActual[6], int Vida[6], int Maximo)

{
    int opcion;

    for (int i = 0; i < Maximo; i++)
    {
        do
        {
            system("cls");
            cout << "======================================================\n";
            cout << "   SELECCIONA A TU EQUIPO " << NombreJugador << "!       \n";
            cout << "======================================================\n\n";

            cout << "Tu equipo actual (" << i << "/" << Maximo << "):\n";
            for (int j = 0; j < i; j++)
            {
                cout << " - " << ListaPokemon[EquipoActual[j]] << "\n";
            }

            if (i == 0)
            {
                cout << " [Vacio]\n";
            }

            cout << "\n------------------------------------------------------\n";
            cout << "Elige tu Pokemon numero " << i + 1 << ":\n";

            for (int k = 0; k < 12; k++)
            {
                cout << k + 1 << " - " << ListaPokemon[k] << "\n";
            }

            cout << "\nSelecciona un pokemon (1 - 12): ";
            cin >> opcion;

            if (cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\nOpcion invalida. Intente nuevamente.\nIngrese un numero (1-12) unicamente.\n";
                pausar();
                opcion = -1;
                continue;
            }

            if (opcion < 1 || opcion > 12)
            {
                cout << "\nOpcion invalida. Intente nuevamente.\n";
                pausar();
                continue;
            }

            bool Seleccionado = false;
            for (int j = 0; j < i; j++)
            {
                if (EquipoActual[j] == (opcion - 1))
                {
                    Seleccionado = true;
                    break;
                }
            }

            if (Seleccionado)
            {
                cout << "\n--ATENCION!--\n"<< ListaPokemon[opcion - 1] << " ya forma parte de tu equipo.\n";
                cout << "Por favor, selecciona un Pokemon diferente. \n";
                pausar();
                opcion = -1;
            }
        }

        while (opcion < 1 || opcion > 12);

        EquipoActual[i] = opcion - 1;

        Vida[i] = VidaPokemones[EquipoActual[i]];

        cout << "\n"
            << ListaPokemon[EquipoActual[i]] << " se ha unido a tu equipo!\n";
        pausar();
    }

    system("cls");

    cout << "======================================================\n";
    cout << "   TU EQUIPO ESTA COMPLETO " << NombreJugador << "!       \n";
    cout << "======================================================\n\n";

    for (int i = 0; i < 6; i++)
    {
        cout << i + 1 << " - " << ListaPokemon[EquipoActual[i]] << "\n";
    }

    pausar();
}

void PerfilJugador(int NumeroJugador, string &j1)
{
    system("cls");

    cout << "===================\n";
    cout << "     JUGADOR " << NumeroJugador << "\n";
    cout << "===================\n\n";

    cout << "Ingrese su nombre de usuario: ";
    cin >> j1;
}

string NuevaPartida()
{
    string NombrePartida;

    cout << "=========================================\n";
    cout << "            PARTIDA NUEVA              \n";
    cout << "=========================================\n\n";

    cout << "Ingrese un nombre para la nueva partida: ";
    cin >> NombrePartida;

    NombrePartida = NombrePartida + ".txt";

    ofstream archivo;
    archivo.open(NombrePartida);

    if (!archivo.is_open())
    {
        cout << "Error al crear la partida.\n";
        return "";
    }
    else
    {
        cout << "Partida '" << NombrePartida << "' creada con exito!\n";
        archivo.close();

        pausar();
    }

    return NombrePartida;
}

void AutoGuardado(string NombreArchivo, string j1, int Equipo1[], string j2, int Equipo2[])
{
    ofstream archivo;
    archivo.open(NombreArchivo);

    if (!archivo.is_open())
    {
        cout << "\n--ERROR--\nNo se pudo guardar la partida.\n";
        return;
    }
    archivo << j1 << "\n";
    for (int i = 0; i < 6; i++)
    {
        archivo << Equipo1[i] << "\n";
    }
    archivo << j2 << "\n";
    for (int i = 0; i < 6; i++)
    {
        archivo << Equipo2[i] << "\n";
    }

    archivo.close();
    cout << "Partida guardada exitosamente!\n";
}

void GuardarPartida(string NombreArchivo, string j1, int Equipo1[], int Vida1[], int ActualJ1, string j2, int Equipo2[], int Vida2[], int ActualJ2, int turno)
{
    ofstream archivo;
    archivo.open(NombreArchivo);

    if (!archivo.is_open())
    {
        cout << "\n--ERROR--\nNo se pudo guardar la partida.\n";
        return;
    }

    archivo << j1 << "\n";
    archivo << j2 << "\n";
    archivo << ActualJ1 << "\n";
    archivo << ActualJ2 << "\n";
    archivo << turno << "\n";

    for (int i = 0; i < 6; i++)
    {
        archivo << Equipo1[i] << " " << Vida1[i] << "\n";
    }

    for (int i = 0; i < 6; i++)
    {
        archivo << Equipo2[i] << " " << Vida2[i] << "\n";
    }

    archivo.close();
    cout << "Partida guardada exitosamente!\n";
}

bool CargarPartida(string &NombreArchivo, string &j1, int EquipoJ1[], int Vida1[], int &ActualJ1, string &j2, int EquipoJ2[], int Vida2[], int &ActualJ2, int &turno)
{
    system("cls");

    cout << "=========================================\n";
    cout << "            CARGAR PARTIDA               \n";
    cout << "=========================================\n\n";

    cout << "Ingrese el nombre de su partida: ";
    cin >> NombreArchivo;

    NombreArchivo = NombreArchivo + ".txt";

    ifstream archivo;
    archivo.open(NombreArchivo);

    if (!archivo.is_open())
    {
        cout << "\nNo se encontro ninguna partida con el nombre '" << NombreArchivo << "'\n";
        cout << "Intentelo nuevamente.\n\n";

        NombreArchivo = "";
        pausar();
        return false;
    }

    archivo >> j1;
    archivo >> j2;
    archivo >> ActualJ1;
    archivo >> ActualJ2;
    archivo >> turno;

    for (int i = 0; i < 6; i++)
    {
        archivo >> EquipoJ1[i] >> Vida1[i];
    }


    for (int i = 0; i < 6; i++)
    {
        archivo >> EquipoJ2[i] >> Vida2[i];
    }

    archivo.close();

    cout << "\nLa partida '" << NombreArchivo << "' se cargo con exito!\n";
    cout << "Jugadores en la batalla: " << j1 << " VS " << j2 << "\n\n";

    pausar();
    return true;
}

void Logo()
{

    cout << R"(
                                      ,'\
         _.----.       ____         ,'  _\   ___    ___     ___
     _,-'       `.    |    |  /`.   \,-'    |   \  /   |   |    \  |`.
    \      __    \    '-.  | /   `.  ___    |    \/    |   '-.   \ |  |
     \.    \ \   |  __  |  |/    ,','_  `.  |          | __  |    \|  |
       \    \/   /,' _`.|       ,'/ / / /   |          ,' _`.|     |  |
        \     ,-'/  / \ \     ,'  | \/ / ,`.|         /  / \ \  |     |
         \    \ |   \_/  |    `-. \    `'  /|  |    ||   \_/  | |\    |
          \    \ \      /       `-.`.___,-' |  |\  /| \      /  | |   |
           \    \ `.__,'|  |`-._    `|      |__| \/ |  `.__,'|  | |   |
            \_.-'       |__|    `-._ |               '-.|    '-.| |   |
                                    `'                            '-._|
    )" << "\n";
}

void Bienvenida()
{
    cout << "                    ========================================\n";
    cout << "                        BIENVENIDOS A LA BATALLA POKEMON               \n";
    cout << "                    ========================================\n";
}

void verificacion(string j1, string j2, int poke1[], int poke2[], int vidaJ1[], int vidaJ2[], int &turno, bool &juego, int &ganador, int &actualJ1, int &actualJ2)
{
    if (vidaJ1[actualJ1] <= 0)
    {
        cout << "\n======================================================";
        cout << "\n EL POKEMON " << ListaPokemon[poke1[actualJ1]] << " DE " << j1 << " SE HA DEBILITADO!";
        cout << "\n======================================================\n";

        int siguienteJ1 = -1;
        for (int i = 0; i < 6; i++)
        {
            if (vidaJ1[i] > 0)
            {
                siguienteJ1 = i;
                break;
            }
        }

        if (siguienteJ1 != -1)
        {
            actualJ1 = siguienteJ1;
            
            cout << "\n  ["<< j1 << "]"<< " retira a su Pokemon debilitado...";
            cout << "\n   " << j1 << " envia a " << ListaPokemon[poke1[actualJ1]] << " a la batalla!\n";
            pausar();
            return;
        }
        else
        {
            ganador = 2;
            juego = false;
            return;
        }
    }

    else if (vidaJ2[actualJ2] <= 0)
    {
        cout << "\n======================================================";
        cout << "\n EL POKEMON " << ListaPokemon[poke2[actualJ2]] << " DE " << j2 << " SE HA DEBILITADO!";
        cout << "\n======================================================\n";

        int siguienteJ2 = -1;
        for (int i = 0; i < 6; i++)
        {
            if (vidaJ2[i] > 0)
            {
                siguienteJ2 = i;
                break;
            }
        }

        if (siguienteJ2 != -1)
        {
            actualJ2 = siguienteJ2;
            
            cout << "\n  ["<< j2 << "]" << " retira a su Pokemon debilitado...";
            cout << "\n   " << j2 << " envia a " << ListaPokemon[poke2[actualJ2]] << " a la batalla!\n";
            pausar();
            return;
        }
        else
        {
            ganador = 1;
            juego = false;
            return;
        }
    }
}

// Función para menú de la pelea
int menu(int turno, string j1, string j2)
{
    int opcion;
    cout << endl<< endl;
cout << "=========================================\n";
cout << "           ES TU TURNO: " << (turno == 1 ? j1 : j2) << "!\n";
cout << "=========================================\n" 
        << "1. Usar ataque 1 \n"
        << "2. Usar ataque 2\n"
        << "3. Cambiar pokemon\n"
        << "4. Rendirse \n";
cout << "=========================================\n";
    cout << "Para continuar seleccione una opcion: ";
    cin >> opcion;

    if (Invalido())
    {
        opcion = 0;
    }

    else if (opcion < 1 || opcion > 4)
    {
        cout << "\nOpcion invalida. Intenta nuevamente. \n" << endl;
    }

    return opcion;
}

// Función Ataque 1
void ataque1(int vidaJ1[], int vidaJ2[], int poke1[], int poke2[], int dano[12][2], int actualJ1, int actualJ2, int &turno)
{
    cout << "\nUsaste el ataque 1!\n" << endl;
    if (turno == 1)
    {
        vidaJ2[actualJ2] = vidaJ2[actualJ2] - dano[poke1[actualJ1]][0];

        if (vidaJ2[actualJ2] < 0)
        {
            vidaJ2[actualJ2] = 0;
        }
        cout << "Vida del rival: " << vidaJ2[actualJ2] << endl;
        turno = 2;
    }
    else
    {
        vidaJ1[actualJ1] = vidaJ1[actualJ1] - dano[poke2[actualJ2]][0];

        if (vidaJ1[actualJ1] < 0)
        {
            vidaJ1[actualJ1] = 0;
        }
        cout << "Vida del rival: " << vidaJ1[actualJ1] << endl;
        turno = 1;
    }
}

// Función Ataque 2
void ataque2(int vidaJ1[], int vidaJ2[], int poke1[], int poke2[], int dano[12][2], int actualJ1, int actualJ2, int &turno)
{
    cout << "\nUsaste el ataque 2!\n" << endl;
    if (turno == 1)
    {
        vidaJ2[actualJ2] = vidaJ2[actualJ2] - dano[poke1[actualJ1]][1];

        if (vidaJ2[actualJ2] < 0)
        {
            vidaJ2[actualJ2] = 0;
        }
        cout << "Vida del rival: " << vidaJ2[actualJ2] << endl;
        turno = 2;
    }
    else
    {
        vidaJ1[actualJ1] = vidaJ1[actualJ1] - dano[poke2[actualJ2]][1];

        if (vidaJ1[actualJ1] < 0)
        {
            vidaJ1[actualJ1] = 0;
        }
        cout << "Vida del rival: " << vidaJ1[actualJ1] << endl;
        turno = 1;
    }
}

// Función para cambiar pokemon
void cambio(string ListaPokemon[], int poke1[], int poke2[], int vidaJ1[], int vidaJ2[], int &actualJ1, int &actualJ2, int &newSelect, int &turno)
{
    // Menú que muestra los pokemon disponibles para cambiar
    cout << "\n================================" << endl;
    cout << "     POKEMONS EN TU EQUIPO:     " << endl;
    cout << "================================" << endl;

    if (turno == 1)
    {
        for (int i = 0; i < 6; i++)
        {
            cout << i + 1 << "- " << ListaPokemon[poke1[i]] << " - Vida: " << vidaJ1[i] << endl;
            
            if (i == actualJ1) cout << " [EN COMBATE]";
            if (vidaJ1[i] <= 0) cout << " [DEBILITADO]";
            cout << endl;
        }

        cout << "\nEscoge un nuevo pokemon (1 - 6): " << endl;
        cin >> newSelect;

        if (Invalido())
        {
            newSelect = -1;
        }

        while (newSelect < 1 || newSelect > 6 || vidaJ1[newSelect - 1] <= 0 || (newSelect - 1) == actualJ1)
        {
            
            if (newSelect == -1)
            {
                cout << "Ingrese unicamente un numero entero (1 - 6): ";
                cin >> newSelect;
                if (Invalido()) newSelect = -1;
            }
            else if (newSelect >= 1 && newSelect <= 6 && (newSelect - 1) == actualJ1)
            {
                cout << "Pokemon en batalla. Selecciona uno diferente! : ";
                cin >> newSelect;
                if (Invalido()) newSelect = -1;
            }
            else
            {
                cout << "Opcion incorrecta o Pokemon debilitado. Elige uno con vida: ";
                cin >> newSelect;
                if (Invalido()) newSelect = -1;
            }
        }

        actualJ1 = newSelect - 1;

        cout << "\nHas envidado a " << ListaPokemon[poke1[actualJ1]] << " a la batalla!" << endl;
        turno = 2;
    }
    else
    {
        for (int i = 0; i < 6; i++)
        {
            cout << i + 1 << "- " << ListaPokemon[poke2[i]] << " - Vida: " << vidaJ2[i] << endl;
            
            if (i == actualJ2) cout << " [EN COMBATE]";
            if (vidaJ2[i] <= 0) cout << " [DEBILITADO]";
            cout << endl;
        }

        cout << "\nEscoge un nuevo pokemon (1 - 6): " << endl;
        cin >> newSelect;

        if (Invalido())
        {
            newSelect = -1;
        }

        while (newSelect < 1 || newSelect > 6 || vidaJ2[newSelect - 1] <= 0 || (newSelect - 1) == actualJ2)
        {
            
            if(newSelect == -1)
            {
                cout << "Ingrese unicamente un numero entero (1 - 6): ";
                cin >> newSelect;
                if (Invalido()) newSelect = -1;
            }
            else if (newSelect >= 1 && newSelect <= 6 && (newSelect - 1) == actualJ2)
            {
                cout << "Pokemon en batalla. Selecciona uno diferente! : ";
                cin >> newSelect;
                if (Invalido()) newSelect = -1;
            }
            else
            {
            cout << "Opcion incorrecta o Pokemon debilitado. Elige uno con vida: ";
            cin >> newSelect;
            if (Invalido()) newSelect = -1;
            }
        }

        actualJ2 = newSelect - 1;

        cout << "\nHas envidado a " << ListaPokemon[poke2[actualJ2]] << " a la batalla!" << endl;
        turno = 1;
}
}

// Función para rendirse
void rendirse(int &ganador, bool &juego, int &turno)
{
    cout << "Te has rendido " << endl;
    if (turno == 1)
    {
        ganador = 2;
        juego = false;
    }
    else
    {
        ganador = 1;
        juego = false;
    }
}

// Función para opción invalida
void invalido(int &turno)
{
    cout << "Opcion invalida. Pierdes turno." << endl;
    if (turno == 1)
    {
        turno = 2;
    }
    else
    {
        turno = 1;
    }
}

// Función para la pelea

    void DeterminarGanador(int ganador, string j1, string j2)
{
//Funcion para determinar ganador
    if (ganador == 1)
    {
        cout << "======================\n";
        cout << "  EL GANADOR ES " << j1 << "\n";
        cout << "======================\n";
        cout << "\nMUCHAS FELICIDADES " << j1 << endl;
    }
    else
    {
        cout << "======================\n";
        cout << "  EL GANADOR ES " << j2 << "\n";
        cout << "======================\n";
        cout << "\nMUCHAS FELICIDADES " << j2 << endl;
    }

    cout << "====================\n";
    cout << " GRACIAS POR JUGAR!\n";
    cout << "====================\n";
    cout << "\n\nSaliendo del juego.... " << endl;

    }

