#include <stdio.h>
#include <string.h>

#define MAPA_SIZE 7

#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define RESET   "\033[0m"

void mostrarMapaNormal(int jogadorX, int jogadorY, int relicX, int relicY, int temRelic) {
    char mapa[MAPA_SIZE][MAPA_SIZE];

    for (int y = 0; y < MAPA_SIZE; y++) {
        for (int x = 0; x < MAPA_SIZE; x++) {
            if (y == 0 || y == MAPA_SIZE - 1) {
                mapa[y][x] = '-';  
            } else if (x == 0 || x == MAPA_SIZE - 1) {
                mapa[y][x] = '|';  
            } else {
                mapa[y][x] = ' ';  
            }
        }
    }

    mapa[2][3] = '|';
    mapa[3][3] = '|';
    mapa[4][3] = '|';
    mapa[1][1] = 'E'; 

    if (!temRelic) {
        mapa[relicY][relicX] = 'R'; 
    }

    mapa[jogadorY][jogadorX] = 'X'; 

    printf("\nMapa da Masmorra (Modo Normal):\n");
    printf("Legenda: ");
    printf(BLUE "J" RESET " = Jose, ");
    printf(YELLOW "R" RESET " = reliquia, ");
    printf(GREEN "X" RESET " = voce\n\n");

    for (int y = 0; y < MAPA_SIZE; y++) {
        for (int x = 0; x < MAPA_SIZE; x++) {
            char simbolo = mapa[y][x];
            if (simbolo == 'X') {
                printf(GREEN "X " RESET);
            } else if (simbolo == 'R') {
                printf(YELLOW "R " RESET);
            } else if (simbolo == 'E') {
                printf(BLUE "J " RESET);
            } else if (simbolo == '|' || simbolo == '-') {
                printf(MAGENTA "%c " RESET, simbolo);
            } else {
                printf("  ");
            }
        }
        printf("\n");
    }
    printf("\n");
}

int posicaoLivre(int x, int y) {
    if (x < 0 || x >= MAPA_SIZE || y < 0 || y >= MAPA_SIZE) return 0;
    if (y == 0 || y == MAPA_SIZE - 1) return 0;
    if (x == 0 || x == MAPA_SIZE - 1) return 0;
    if ((x == 3 && (y == 2 || y == 3 || y == 4)) || (x == 5 && y == 5)) return 0;
    return 1;
}

void modoNormal(char nick[]) {
    char comando[20];
    int x = 1, y = 1;
    int temRelic = 0;

    int relicX = 4, relicY = 5;

    printf("\nSeja bem vindo, %s!\n", nick);
    printf("-- A cacada da reliquia perdida de jose -- \n");
    printf("Comandos: cima = w, baixo = s, direita = d, esquerda = a, inventario = b, sair = f\n\n");

    while (1) {
        mostrarMapaNormal(x, y, relicX, relicY, temRelic);
        printf("Voce esta em (%d, %d).\n", x, y);

        if (x == 1 && y == 1 && temRelic == 1) {
            printf(GREEN "Voce entregou a reliquia para jose.\n" RESET);
            printf(GREEN "Parabens, %s, voce recuperou a reliquia perdida de Jose!\n" RESET, nick);
            break;
        }

        if (x == relicX && y == relicY && temRelic == 0) {
            printf(YELLOW "Voce encontrou a reliquia de jose.\n" RESET);
            printf(YELLOW "reliquia adicionada ao seu inventario.\n" RESET);
            temRelic = 1;
        }

        printf("Digite um comando: ");
        scanf("%s", comando);

        int novoX = x;
        int novoY = y;

        if (strcmp(comando, "f") == 0) {
            printf("Saindo do jogo...\n");
            break;
        } else if (strcmp(comando, "w") == 0) {
            novoY = y - 1;
        } else if (strcmp(comando, "s") == 0) {
            novoY = y + 1;
        } else if (strcmp(comando, "d") == 0) {
            novoX = x + 1;
        } else if (strcmp(comando, "a") == 0) {
            novoX = x - 1;
        } else if (strcmp(comando, "b") == 0) {
            if (temRelic) printf(YELLOW "Voce esta carregando a reliquia de jose, cuidado!!!\n" RESET);
            else printf("Seu inventario esta vazio.\n");
            continue;
        } else {
            printf(RED "Comando invalido.\n" RESET);
            continue;
        }

        if (posicaoLivre(novoX, novoY)) {
            x = novoX;
            y = novoY;
        } else {
            printf(RED "Voce bateu em uma parede!! preste mais atencao. BURRO!!\n" RESET);
        }
    }
}

int main() {
    char nick[50];
    printf("-- Explorador de Masmorras Solo --\n");
    printf("Digite seu nick: ");
    fgets(nick, sizeof(nick), stdin);

    size_t len = strlen(nick);
    if (len > 0 && nick[len - 1] == '\n') {
        nick[len - 1] = '\0';
    }

    modoNormal(nick);
    return 0;
}

