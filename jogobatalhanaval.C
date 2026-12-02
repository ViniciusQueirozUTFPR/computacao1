//Alunos: Vinicius de Queiroz Costa e Eduardo Nunes

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 4
#define NAVIOS 4

char tab[N][N];
char nav[N][N];
char simbolos[3] = {'X', 'Y', 'Z'};

void desenha() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) printf("%c ", tab[i][j]);
        printf("\n");
    }
    printf("-------\n");
}

int restantes() {
    int n = 0;
    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++)
            if (nav[i][j] == 'N') n++;
    return n;
}

int main() {
    srand(time(NULL));
    FILE *f = fopen("partidas.txt", "a");

    for (int i = 0; i < N; i++)
        for (int j = 0; j < N; j++) { tab[i][j] = 'O'; nav[i][j] = '.'; }

    for (int k = 0; k < NAVIOS; ) {
        int i = rand() % N, j = rand() % N;
        if (nav[i][j] == '.') { nav[i][j] = 'N'; k++; }
    }

    int vez = 0;
    int perde[3] = {0, 0, 0};
    desenha();

    while (restantes() > 0) {
        char s = simbolos[vez];
        if (perde[vez]) {
            printf("%c perdeu a vez!\n", s);
            perde[vez] = 0;
            vez = (vez + 1) % 3;
            continue;
        }
        int x, y;
        if (s == 'Z') {
            do { x = rand() % N; y = rand() % N; } while (tab[x][y] != 'O');
        } else {
            do {
                printf("Jogador %c (linha coluna): ", s);
                scanf("%d %d", &x, &y);
                x--; y--;
            } while (x < 0 || x >= N || y < 0 || y >= N || tab[x][y] != 'O');
        }

        if (nav[x][y] == 'N') {
            tab[x][y] = 'N';
            nav[x][y] = '.';
            printf("%c acertou! Joga de novo.\n", s);
            fprintf(f, "%c %d,%d acertou\n", s, x + 1, y + 1);
        } else {
            tab[x][y] = s;
            printf("%c errou.\n", s);
            fprintf(f, "%c %d,%d errou\n", s, x + 1, y + 1);
            if (x == y) perde[vez] = 1;
            vez = (vez + 1) % 3;
        }
        desenha();
    }
    printf("%c afundou o ultimo navio e venceu!\n", simbolos[vez]);
    fprintf(f, "Resultado: %c venceu\n---\n", simbolos[vez]);
    fclose(f);
    return 0;
}
