
#include <iostream>            // 1) Incluye la librería para entrada/salida (cout, cin).
#include <vector>              // 2) Usaremos std::vector para manejar listas dinámicas (casillas libres).
#include <cstdlib>             // 3) rand(), srand() para números aleatorios.
#include <ctime>               // 4) time() para obtener la hora actual (semilla del RNG).
#include <limits>              // 5) numeric_limits para limpiar el buffer de cin.

using namespace std;           // 6) Evita escribir std:: en cada uso (cout, vector, etc.).

const int TAMANO = 3;          // 7) Tamaño del tablero (3x3).
char tablero[TAMANO][TAMANO];  // 8) Matriz global 3x3 que representa el tablero.
int puntuacionJugador = 0;     // 9) Contador global de victorias del jugador.
int puntuacionComputadora = 0; // 10) Contador global de victorias de la computadora.

// 11) Reinicia el tablero con caracteres '1'..'9' para indicar casillas disponibles.
void resetTablero() {
    for (int i = 0; i < TAMANO; ++i)                 // 12) Recorre filas.
        for (int j = 0; j < TAMANO; ++j)             // 13) Recorre columnas.
            tablero[i][j] = char('1' + i * TAMANO + j); // 14) Asigna '1'..'9' según la posición.
}

// 15) Dibuja el tablero formateado en la consola.
void dibujarTablero() {
    cout << " " << tablero[0][0] << " | " << tablero[0][1] << " | " << tablero[0][2] << "\n"; // 16) Fila 0
    cout << "---+---+---\n";                                                                   // 17) Separador
    cout << " " << tablero[1][0] << " | " << tablero[1][1] << " | " << tablero[1][2] << "\n"; // 18) Fila 1
    cout << "---+---+---\n";                                                                   // 19) Separador
    cout << " " << tablero[2][0] << " | " << tablero[2][1] << " | " << tablero[2][2] << "\n"; // 20) Fila 2
}

// 21) Revisa si la ficha f ('X' o 'O') tiene 3 en línea.
bool verificarGanador(char f) {
    // 22) Revisa filas y columnas.
    for (int i = 0; i < TAMANO; ++i) {
        if (tablero[i][0] == f && tablero[i][1] == f && tablero[i][2] == f) return true; // 23) Fila i
        if (tablero[0][i] == f && tablero[1][i] == f && tablero[2][i] == f) return true; // 24) Columna i
    }
    // 25) Revisa diagonales.
    if (tablero[0][0] == f && tablero[1][1] == f && tablero[2][2] == f) return true;     // 26) Diagonal principal
    if (tablero[0][2] == f && tablero[1][1] == f && tablero[2][0] == f) return true;     // 27) Diagonal secundaria
    return false;                                                                         // 28) Si no, no hay ganador.
}

// 29) Indica si hay al menos una casilla aún sin ocupar ('1'..'9').
bool hayCasillasLibres() {
    for (int i = 0; i < TAMANO; ++i)
        for (int j = 0; j < TAMANO; ++j)
            if (tablero[i][j] != 'X' && tablero[i][j] != 'O') return true; // 30) Encuentra libre → true.
    return false;                                                           // 31) Ninguna libre → false.
}

// 32) Verifica si un número de casilla (1..9) es válido y está libre.
bool casillaLibre(int casilla) {
    if (casilla < 1 || casilla > 9) return false;                      // 33) Fuera de rango.
    int f = (casilla - 1) / TAMANO;                                    // 34) Fila a partir del número.
    int c = (casilla - 1) % TAMANO;                                    // 35) Columna a partir del número.
    return tablero[f][c] != 'X' && tablero[f][c] != 'O';               // 36) True si no hay ficha.
}

// 37) Coloca una ficha ('X' o 'O') en la casilla (1..9).
void colocar(int casilla, char ficha) {
    int f = (casilla - 1) / TAMANO;                                    // 38) Calcula fila.
    int c = (casilla - 1) % TAMANO;                                    // 39) Calcula columna.
    tablero[f][c] = ficha;                                             // 40) Escribe la ficha.
}

// 41) Pide al jugador una casilla válida y la coloca.
void movimientoJugador() {
    int casilla;                                                        // 42) Variable para la entrada.
    while (true) {                                                      // 43) Reintenta hasta que sea válida.
        cout << "Ingrese el número de casilla (1-9): ";                 // 44) Mensaje.
        if (!(cin >> casilla)) {                                        // 45) Si la lectura falla (letras, etc.).
            cin.clear();                                                // 46) Limpia el estado de error.
            cin.ignore(numeric_limits<streamsize>::max(), '\n');        // 47) Descarta basura del buffer.
            cout << "Entrada inválida. Intente de nuevo.\n";            // 48) Aviso.
            continue;                                                   // 49) Repite el ciclo.
        }
        if (!casillaLibre(casilla)) {                                   // 50) Rango u ocupada.
            cout << "Casilla inválida u ocupada. Intente de nuevo.\n";  // 51) Aviso.
            continue;                                                   // 52) Repite.
        }
        colocar(casilla, 'X');                                          // 53) Coloca la 'X'.
        break;                                                          // 54) Sale del bucle.
    }
}

// 55) Busca una jugada que haga ganar a 'ficha' en el siguiente movimiento.
//     Simula cada casilla libre, verifica si gana, y revierte si no.
int jugadaGanadora(char ficha) {
    for (int cas = 1; cas <= 9; ++cas) {                                // 56) Recorre todas las casillas.
        if (!casillaLibre(cas)) continue;                               // 57) Salta ocupadas.
        colocar(cas, ficha);                                            // 58) Simula colocar.
        bool gana = verificarGanador(ficha);                            // 59) ¿Gana con esta jugada?
        colocar(cas, char('0' + cas));                                  // 60) Revierte al número original.
        if (gana) return cas;                                           // 61) Si ganaba, devuelve esa casilla.
    }
    return -1;                                                          // 62) No hay jugada ganadora inmediata.
}

// 63) Movimiento de la computadora: ganar > bloquear > aleatorio.
void movimientoComputadora() {
    int cas = jugadaGanadora('O');                                      // 64) 1) ¿Puede ganar ya?
    if (cas != -1) { colocar(cas, 'O'); return; }                       // 65) Si sí, juega ahí.

    cas = jugadaGanadora('X');                                          // 66) 2) ¿Debe bloquear al jugador?
    if (cas != -1) { colocar(cas, 'O'); return; }                       // 67) Si sí, bloquea.

    vector<int> libres;                                                 // 68) 3) Recolecta casillas libres.
    for (int i = 1; i <= 9; ++i) if (casillaLibre(i)) libres.push_back(i); // 69) Llena el vector.
    if (!libres.empty()) {                                              // 70) Si hay libres…
        int idx = rand() % libres.size();                               // 71) Elige un índice aleatorio.
        colocar(libres[idx], 'O');                                      // 72) Coloca 'O' en esa casilla.
    }
}

// 73) Función principal: gestiona partidas, turnos y puntuación.
int main() {
    ios::sync_with_stdio(false);                                        // 74) Acelera I/O (opcional).
    cin.tie(nullptr);                                                   // 75) Desacopla cin de cout (opcional).

    srand(static_cast<unsigned>(time(nullptr)));                        // 76) Semilla del RNG UNA vez.
    char opcion;                                                        // 77) Guardará 's' o 'n' para rejugar.

    do {                                                                // 78) Bucle de “partidas”.
        resetTablero();                                                 // 79) Prepara tablero 1..9.
        bool fin = false;                                               // 80) Marca fin de la partida actual.
        char turno = 'X';                                               // 81) Comienza el jugador.

        while (!fin) {                                                  // 82) Bucle de “turnos”.
            dibujarTablero();                                           // 83) Muestra el estado actual.

            if (turno == 'X') {                                         // 84) Turno del jugador.
                movimientoJugador();                                    // 85) Pide y valida jugada.
                if (verificarGanador('X')) {                            // 86) ¿Ganó el jugador?
                    dibujarTablero();                                   // 87) Muestra tablero final.
                    cout << "¡Jugador gana!\n";                         // 88) Mensaje.
                    ++puntuacionJugador;                                // 89) Suma punto.
                    fin = true;                                         // 90) Termina la partida.
                }
            } else {                                                    // 91) Turno de la computadora.
                movimientoComputadora();                                // 92) Elige jugada según estrategia.
                if (verificarGanador('O')) {                            // 93) ¿Ganó la compu?
                    dibujarTablero();                                   // 94) Muestra tablero final.
                    cout << "¡Computadora gana!\n";                     // 95) Mensaje.
                    ++puntuacionComputadora;                            // 96) Suma punto.
                    fin = true;                                         // 97) Termina la partida.
                }
            }

            if (!fin && !hayCasillasLibres()) {                         // 98) Si no hay ganador y no hay libres…
                dibujarTablero();                                       // 99) Muestra tablero final.
                cout << "¡Empate!\n";                                   // 100) Mensaje de empate.
                fin = true;                                             // 101) Termina la partida.
            }

            if (!fin)                                                   // 102) Si sigue la partida…
                turno = (turno == 'X') ? 'O' : 'X';                     // 103) Cambia de turno.
        }

        cout << "Puntuación: Jugador " << puntuacionJugador             // 104) Muestra marcador.
             << " - Computadora " << puntuacionComputadora << "\n";

        cout << "¿Desea jugar de nuevo? (s/n): ";                       // 105) Pregunta si rejugar.
        cin >> opcion;                                                  // 106) Lee respuesta.
    } while (opcion == 's' || opcion == 'S');                           // 107) Repite si dijo sí.

    return 0;                                                           // 108) Fin del programa.
}



//me apoye con IA y con algunos companeros para realizar este codigo de un juego de gato en c++