#include <iostream>
#include <fstream>
#include <string>
#include <limits>
#include "funciones.cpp"

using namespace std;

int main ()
{
    string PokemonLista[12] = {"Blastoise", "Gyarados", "Vaporeon", "Charizard", "Arcanine", "Flareon", "Venusaur", "Sceptile", "Leafeon", "Raichu", "Ampharos", "Jolteon"};

    int VidaPokemones[12] = {79, 95, 130, 78, 90, 65, 80, 70, 65, 60, 90, 65};

    int DanhoPokemones[12][2] = 
    {
        {45, 20},
        {30, 20},
        {40, 15},
        {30, 25},
        {30, 20},
        {40, 15},
        {30, 10},
        {30, 15},
        {50, 15},
        {30, 20},
        {25, 15},
        {25, 20},
    };

    int Equipo1[6], Vida1[6], Equipo2[6], Vida2[6];
    int opcionMenu = 0, opcionBatalla = 0;
    int PokemonActual1 = 0, PokemonActual2 = 0, turno = 1, ganador, Seleccionado = 0;

    string Jugador1 = "", Jugador2 = "", NombrePartida = "";
    bool juego = false;

    system("cls");

    Logo(); //Funcion para generar el logo de POKEMON en ascii 
    Bienvenida(); 
    pausar();

while (opcionMenu != 3)
{
    opcionMenu = GenerarMenu();

    switch (opcionMenu)
    {
        case 1: //Nueva Partida
            NombrePartida = NuevaPartida();

            PerfilJugador (1, Jugador1);
            SeleccionEquipo(Jugador1, Equipo1, Vida1, 6);
            
            PerfilJugador (2, Jugador2);
            SeleccionEquipo(Jugador2, Equipo2, Vida2, 6);

            PokemonActual1 = 0;
            PokemonActual2 = 0;
            turno = 1;
            juego = true;

            cout << "\n---AUTOGUARDADO---\n";
            GuardarPartida(NombrePartida, Jugador1, Equipo1, Vida1, PokemonActual1, Jugador2, Equipo2, Vida2, PokemonActual2, turno);
            break;

        case 2: 
            if (CargarPartida (NombrePartida, Jugador1, Equipo1, Vida1, PokemonActual1, Jugador2, Equipo2, Vida2, PokemonActual2, turno))
            {
                juego = true;
            }
            break;

        case 3: //Salir
            cout << "\nSaliendo del juego...\nHasta la proxima!\n";
            juego = false;
        break;
    }

    while (juego == true) 
    {
        verificacion(Jugador1, Jugador2, Equipo1, Equipo2, Vida1, Vida2, turno, juego, ganador, PokemonActual1, PokemonActual2);
        
        if (juego == false) break;

        opcionBatalla = menu(turno, Jugador1, Jugador2);
        
            switch (opcionBatalla)
            {
                case 1:
                    ataque1(Vida1, Vida2, Equipo1, Equipo2, DanhoPokemones, PokemonActual1, PokemonActual2, turno);
                break;

                case 2:
                    ataque2(Vida1, Vida2, Equipo1, Equipo2, DanhoPokemones, PokemonActual1, PokemonActual2, turno);
                break;

                case 3:
                    cambio(ListaPokemon, Equipo1, Equipo2, Vida1, Vida2, PokemonActual1, PokemonActual2, Seleccionado, turno);
                break;

                case 4:
                    rendirse(ganador, juego, turno);
                break;

                default:
                    invalido(turno);
                break;
            }

            if (juego == false)
            {
                break;
            }
        
    }

    opcionMenu = 3;
}

if (ganador != 0)
{
    DeterminarGanador(ganador, Jugador1, Jugador2);
}

    return 0;

}


