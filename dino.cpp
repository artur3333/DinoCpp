

#include <iostream>
#include <cmath>
#include <ctime>
#include <conio.h>
#include <windows.h>
using namespace std;

const int WIDTH      = 90; // larghezza gioco
const int GROUND_ROW = 16; // posizione del terreno
const int DINO_X     = 8; // colonna del dino
const int MAX_OST    = 50; // serve per il vettore

struct Ostacolo {
    int  x; // colonna del cactus
    bool attivo; // in uso
    bool scored; // se il punto è stato assegnato
};


void gotoxy(int x, int y) { //posiziona il cursore nello spazio
    COORD c = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), c);
}
void nascondiCursore() { // nasconde il cursore del terminale
    CONSOLE_CURSOR_INFO ci = { 1, FALSE };
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &ci);
}
void pulisciRiga(int riga, int larghezza) { // pulisce riga
    gotoxy(0, riga);
    for (int i = 0; i < larghezza; i++) {
        cout << ' ';
    }
}


int main() {
    nascondiCursore();
    system("cls");

    // stati
    int    dinoRiga  = GROUND_ROW - 1; //riga dove si trova dino
    double velocityY = 0.0; // velocità verticale
    bool   isJumping = false;

    // Array di ostacoli
    Ostacolo ostacoli[MAX_OST];
    for (int i = 0; i < MAX_OST; i++) {
        ostacoli[i].attivo = false;
        ostacoli[i].scored = false;
        ostacoli[i].x      = 0;
    }

    // timer e punteggio
    int  spawnTimer  = 0;
    int  spawnSoglia = 25; // timer per la comparizione
    int  score       = 0;
    bool gameOver    = false;

    time_t startTime = time(nullptr); // orologio

    int  prevDinoRiga = dinoRiga; // pulizia dino
    int  prevOstX[MAX_OST]; // pulizia ostacoli
    bool prevOstActive[MAX_OST]; // pulizia ostacoli
    for (int i = 0; i < MAX_OST; i++) { // funzione per pulire solo gli elementi disegnati nel ciclo precedente
        prevOstX[i] = 0;
        prevOstActive[i] = false;
    }


    while (!gameOver) {

        // pulisci solo gli elementi disegnati nel frame precedente
        gotoxy(DINO_X, prevDinoRiga);
        cout << ' ';
        for (int i = 0; i < MAX_OST; i++) {
            if (!prevOstActive[i]) {
                continue;
            }
            if (prevOstX[i] >= 0 && prevOstX[i] < WIDTH) {
                gotoxy(prevOstX[i], GROUND_ROW - 2);
                cout << ' ';
                gotoxy(prevOstX[i], GROUND_ROW - 1);
                cout << ' ';
            }
        }

        if (_kbhit()) { // prende l'input
            int tasto = _getch();
            if (tasto == 224) {
                tasto = _getch();
            }
            if ((tasto == 32 || tasto == 72) && !isJumping) {
                isJumping = true;
                velocityY = -2.5; //SALTO
            }
        }

        if (isJumping) { // fisica: aggiunge velocità verticale che favorisce lo spostapento in basso
            dinoRiga += (int)round(velocityY);
            velocityY += 0.5; // verso il basso a ogni ciclo
            if (dinoRiga >= GROUND_ROW - 1) {
                dinoRiga  = GROUND_ROW - 1;
                isJumping = false;
                velocityY = 0.0;
            }
            if (dinoRiga < 3) {
                dinoRiga = 3;
            }
        }

        spawnTimer++; // questo serve per far comparire gli ostacoli
        if (spawnTimer >= spawnSoglia) { // fa comparire gli ostacoli al tempo
            for (int i = 0; i < MAX_OST; i++) {
                if (!ostacoli[i].attivo) {
                    ostacoli[i].x = WIDTH - 2;  // pari = stesso passo di DINO_X
                    ostacoli[i].attivo = true;
                    ostacoli[i].scored = false;
                    break;
                }
            }
            spawnTimer = 0; // reset
            if (spawnSoglia > 12) {
                spawnSoglia--;
            }
        }


        for (int i = 0; i < MAX_OST; i++) { // aggiorna gli ostacoli
            if (!ostacoli[i].attivo) {
                continue;
            }

            ostacoli[i].x -= 2; //spostamento

            // +10 se il cactus ha superato il dino senza colpirlo
            if (!ostacoli[i].scored && ostacoli[i].x < DINO_X - 1) {
                ostacoli[i].scored = true;
                score += 10;
            }

            // rimuovi se fuori schermo
            if (ostacoli[i].x < -1)
                ostacoli[i].attivo = false;
        }

        // collisioni...
        // Cactus: 1 colonna di larghezza, 2 righe di altezza (GROUND_ROW-2 e GROUND_ROW-1)
        // Dino: "O" a (DINO_X, dinoRiga)
        for (int i = 0; i < MAX_OST; i++) {
            if (!ostacoli[i].attivo) {
                continue;
            }
            int ox = ostacoli[i].x;

            // range +-1 per gestire il passo di 2 colonne per frame
            bool colX = (ox >= DINO_X - 1) && (ox <= DINO_X + 1);
            bool colY = (dinoRiga >= GROUND_ROW - 2);

            if (colX && colY) {
                gameOver = true;
            }
        }

        int secondi = (int)(time(nullptr) - startTime); // calcolo del tempo



        // scritte per il punteggio e tempo in algto
        gotoxy(0, 0);
        cout << "Tempo: " << secondi << "s   Score: " << score << "      ";

        // Dinosauro: "O"
        gotoxy(DINO_X, dinoRiga);
        cout << "O";

        // Cactus: due "#" sovrapposti
        for (int i = 0; i < MAX_OST; i++) {
            if (!ostacoli[i].attivo) {
                continue;
            }
            gotoxy(ostacoli[i].x, GROUND_ROW - 2);
            cout << "#";
            gotoxy(ostacoli[i].x, GROUND_ROW - 1);
            cout << "#";
        }

        // Terreno
        gotoxy(0, GROUND_ROW);
        for (int i = 0; i < WIDTH; i++) {
            if (i % 6 == 0) {
                cout << '_';
            } else {
                cout << '-';
            }
        }

        prevDinoRiga = dinoRiga; // aggiorna le posizioni precedenti per la pulizia
        for (int i = 0; i < MAX_OST; i++) {
            prevOstX[i] = ostacoli[i].x;
            prevOstActive[i] = ostacoli[i].attivo;
        }

        Sleep(60);
    }

    // game over
    int secondiFinali = (int)(time(nullptr) - startTime);
    system("cls");

    gotoxy(WIDTH / 2 - 15, GROUND_ROW / 2);
    cout << "GAME  OVER!";
    gotoxy(WIDTH / 2 - 15, GROUND_ROW / 2 + 2);
    cout << "Tempo:     " << secondiFinali << " secondi";
    gotoxy(WIDTH / 2 - 15, GROUND_ROW / 2 + 3);
    cout << "Punteggio: " << score;
    gotoxy(WIDTH / 2 - 15, GROUND_ROW / 2 + 5);
    cout << "Premi un tasto per uscire...";

    _getch();

    return 0;
}