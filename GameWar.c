#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char nome[30];
    char cor[10];
    int tropas;
} Territorio;

/* atribuirMissao: sorteia uma missão do vetor e copia para destino */
void atribuirMissao(char *destino, char *missoes[], int totalMissoes) {
    int idx = rand() % totalMissoes;
    strcpy(destino, missoes[idx]);
}

/* verificarMissao: verifica se a missão passada (que contém "Cor - Descricao")
   foi cumprida no mapa. Retorna 1 se cumprida, 0 caso contrário. */
int verificarMissao(char *missao, Territorio *mapa, int tamanho) {
    /* extrair cor do prefixo: "Cor - Descricao..." */
    char copia[200];
    strncpy(copia, missao, sizeof(copia)-1);
    copia[sizeof(copia)-1] = '\0';

    char *sep = strstr(copia, " - ");
    if (!sep) return 0;
    *sep = '\0';
    char *cor = copia;
    char *descricao = sep + 3;

    /* regra simples para alguns tipos de missão (detecta por palavras-chave) */
    if (strstr(descricao, "Conquistar 3 territorios") != NULL) {
        int cont = 0;
        for (int i = 0; i < tamanho; i++)
            if (strcmp(mapa[i].cor, cor) == 0) cont++;
        if (cont >= 3) return 1;
        return 0;
    }

    if (strstr(descricao, "Eliminar tropas adversario") != NULL) {
        int soma = 0;
        for (int i = 0; i < tamanho; i++)
            if (strcmp(mapa[i].cor, cor) != 0) soma += mapa[i].tropas;
        if (soma == 0) return 1;
        return 0;
    }

    if (strstr(descricao, "Controlar 2 com >=5") != NULL) {
        int cont = 0;
        for (int i = 0; i < tamanho; i++)
            if (strcmp(mapa[i].cor, cor) == 0 && mapa[i].tropas >= 5) cont++;
        if (cont >= 2) return 1;
        return 0;
    }

    /* fallback: não reconheceu missão */
    return 0;
}

/* exibirMissao: mostra a missão (passagem por valor na string) */
void exibirMissao(char *missao) {
    printf("Sua missao: %s\n", missao);
}

/* atacar: simula ataque entre territórios (rolagem 1..6). 
   Se atacante vencer -> transfere cor e metade das tropas para defensor.
   Se perder -> atacante perde 1 tropa (se tiver). */
void atacar(Territorio *atacante, Territorio *defensor) {
    int rollA = (rand() % 6) + 1;
    int rollD = (rand() % 6) + 1;
    printf("Rolagem: atacante %d x defensor %d\n", rollA, rollD);

    if (rollA > rollD) {
        int moved = atacante->tropas / 2;
        if (moved < 1) moved = 1;
        defensor->tropas = moved;
        strcpy(defensor->cor, atacante->cor);
        atacante->tropas -= moved;
        if (atacante->tropas < 0) atacante->tropas = 0;
        printf("Atacante venceu! Transferidos %d tropas. %s agora e de %s.\n",
               moved, defensor->nome, defensor->cor);
    } else {
        if (atacante->tropas > 0) atacante->tropas -= 1;
        printf("Atacante perdeu 1 tropa.\n");
    }
}

/* exibirMapa: mostra índices, nomes, donos e tropas */
void exibirMapa(Territorio *mapa, int n) {
    printf("\nMapa atual:\n");
    printf("-------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("%2d) %-15s | Dono: %-8s | Tropas: %d\n", i, mapa[i].nome, mapa[i].cor, mapa[i].tropas);
    }
    printf("-------------------------------\n");
}

/* liberarMemoria: libera memória alocada para missões e mapa */
void liberarMemoria(Territorio *mapa, char *missao1, char *missao2) {
    if (mapa) free(mapa);
    if (missao1) free(missao1);
    if (missao2) free(missao2);
}

int main() {
    srand((unsigned int)time(NULL));

    /* vetor de templates de missao (sem cor) */
    char *templates[] = {
        "Conquistar 3 territorios",
        "Eliminar tropas adversario",
        "Controlar 2 com >=5",
        "Conquistar 4 territorios",
        "Controlar 1 com >=7"
    };
    int totalMissoes = sizeof(templates)/sizeof(templates[0]);

    /* criar mapa dinamicamente */
    int nTerr = 6;
    Territorio *mapa = (Territorio*) malloc(sizeof(Territorio) * nTerr);
    /* inicializacao simples */
    strncpy(mapa[0].nome, "Aldeia", sizeof(mapa[0].nome)); strncpy(mapa[0].cor, "Vermelho", sizeof(mapa[0].cor)); mapa[0].tropas = 5;
    strncpy(mapa[1].nome, "Colina", sizeof(mapa[1].nome));   strncpy(mapa[1].cor, "Azul", sizeof(mapa[1].cor));     mapa[1].tropas = 3;
    strncpy(mapa[2].nome, "Lago", sizeof(mapa[2].nome));     strncpy(mapa[2].cor, "Vermelho", sizeof(mapa[2].cor)); mapa[2].tropas = 4;
    strncpy(mapa[3].nome, "Fortim", sizeof(mapa[3].nome));   strncpy(mapa[3].cor, "Azul", sizeof(mapa[3].cor));     mapa[3].tropas = 6;
    strncpy(mapa[4].nome, "Bosque", sizeof(mapa[4].nome));   strncpy(mapa[4].cor, "Neutro", sizeof(mapa[4].cor));   mapa[4].tropas = 2;
    strncpy(mapa[5].nome, "Planicie", sizeof(mapa[5].nome)); strncpy(mapa[5].cor, "Neutro", sizeof(mapa[5].cor));   mapa[5].tropas = 1;

    /* jogadores simples: Vermelho e Azul */
    const char *cor1 = "Vermelho";
    const char *cor2 = "Azul";

    /* alocar missoes dinamicamente e atribuir (atribuirMissao copia template) */
    char *missao1 = (char*) malloc(200);
    char *missao2 = (char*) malloc(200);
    char temp[200];

    /* sortear e prefixar com a cor para identificar dono da missao */
    atribuirMissao(temp, templates, totalMissoes);
    snprintf(missao1, 200, "%s - %s", cor1, temp);

    atribuirMissao(temp, templates, totalMissoes);
    snprintf(missao2, 200, "%s - %s", cor2, temp);

    /* exibir missao apenas no inicio para cada jogador */
    printf("Jogador %s:\n", cor1);
    exibirMissao(missao1);
    printf("\nJogador %s:\n", cor2);
    exibirMissao(missao2);

    int turno = 0; /* 0 -> Vermelho, 1 -> Azul */
    int rodando = 1;

    while (rodando) {
        exibirMapa(mapa, nTerr);
        printf("\nTurno do jogador %s\n", (turno == 0) ? cor1 : cor2);
        printf("Escolha: 1) Atacar  2) Pular  3) Sair do jogo\n");
        int op;
        if (scanf("%d", &op) != 1) break;

        if (op == 1) {
            int idxA, idxD;
            printf("Indice do territorio atacante: ");
            scanf("%d", &idxA);
            printf("Indice do territorio defensor: ");
            scanf("%d", &idxD);

            if (idxA < 0 || idxA >= nTerr || idxD < 0 || idxD >= nTerr) {
                printf("Indices invalidos.\n");
            } else {
                Territorio *at = &mapa[idxA];
                Territorio *de = &mapa[idxD];
                const char *corAtual = (turno == 0) ? cor1 : cor2;

                /* validar: atacante deve pertencer ao jogador e atacar inimigo */
                if (strcmp(at->cor, corAtual) != 0) {
                    printf("Voce so pode atacar com seus territorios.\n");
                } else if (strcmp(de->cor, corAtual) == 0) {
                    printf("Nao pode atacar seu proprio territorio.\n");
                } else if (at->tropas <= 0) {
                    printf("Territorio atacante sem tropas.\n");
                } else {
                    atacar(at, de);
                }
            }
        } else if (op == 2) {
            printf("Jogador pulou.\n");
        } else if (op == 3) {
            printf("Jogo finalizado pelo usuario.\n");
            break;
        } else {
            printf("Opcao invalida.\n");
        }

        /* verificação silenciosa das missoes no final do turno */
        int ok1 = verificarMissao(missao1, mapa, nTerr);
        int ok2 = verificarMissao(missao2, mapa, nTerr);

        if (ok1) {
            printf("\nMissao do %s cumprida! %s vence!\n", cor1, cor1);
            break;
        }
        if (ok2) {
            printf("\nMissao do %s cumprida! %s vence!\n", cor2, cor2);
            break;
        }

        turno = 1 - turno; /* troca jogador */
    }

    liberarMemoria(mapa, missao1, missao2);
    return 0;
}
