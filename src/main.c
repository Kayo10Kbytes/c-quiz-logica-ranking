#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PERG 100
#define MAX_TXT 256
#define ARQ_PERG "data/perguntas.txt"
#define ARQ_RANK "data/ranking.csv"

typedef struct {
    char pergunta[MAX_TXT];
    char altA[MAX_TXT];
    char altB[MAX_TXT];
    char altC[MAX_TXT];
    char altD[MAX_TXT];
    char correta; // 'A','B','C','D'
} Questao;

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void trimNovaLinha(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n-1] == '\n' || s[n-1] == '\r')) {
        s[n-1] = '\0';
        n--;
    }
}

int lerLinhaArquivo(FILE *f, char *dest, int tam) {
    if (!fgets(dest, tam, f)) return 0;
    trimNovaLinha(dest);
    return 1;
}

int carregarQuestoes(Questao q[], int *n) {
    FILE *f = fopen(ARQ_PERG, "r");
    if (!f) {
        printf("Nao foi possivel abrir %s\n", ARQ_PERG);
        return 0;
    }

    *n = 0;
    char linha[MAX_TXT];

    while (*n < MAX_PERG) {
        // Lê pergunta (pula linhas vazias)
        do {
            if (!lerLinhaArquivo(f, linha, sizeof(linha))) {
                fclose(f);
                return 1; // fim normal
            }
        } while (strlen(linha) == 0);

        strncpy(q[*n].pergunta, linha, MAX_TXT);

        // Lê 4 alternativas
        if (!lerLinhaArquivo(f, q[*n].altA, MAX_TXT)) break;
        if (!lerLinhaArquivo(f, q[*n].altB, MAX_TXT)) break;
        if (!lerLinhaArquivo(f, q[*n].altC, MAX_TXT)) break;
        if (!lerLinhaArquivo(f, q[*n].altD, MAX_TXT)) break;

        // Lê correta
        if (!lerLinhaArquivo(f, linha, sizeof(linha))) break;
        if (strlen(linha) == 0) break;
        q[*n].correta = (char)toupper((unsigned char)linha[0]);

        // tenta ler linha em branco separadora (se não tiver, ok)
        lerLinhaArquivo(f, linha, sizeof(linha));

        (*n)++;
    }

    fclose(f);
    return 1;
}

void mostrarQuestao(const Questao *q, int numero) {
    printf("\n===== Questao %d =====\n", numero);
    printf("%s\n\n", q->pergunta);
    printf("A) %s\n", q->altA);
    printf("B) %s\n", q->altB);
    printf("C) %s\n", q->altC);
    printf("D) %s\n", q->altD);
}

char lerResposta() {
    char r;
    printf("\nSua resposta (A/B/C/D): ");
    scanf(" %c", &r);
    limparBuffer();
    return (char)toupper((unsigned char)r);
}

int respostaValida(char r) {
    return (r == 'A' || r == 'B' || r == 'C' || r == 'D');
}

void salvarRanking(const char *nome, int pontos, int total) {
    FILE *f = fopen(ARQ_RANK, "a");
    if (!f) {
        printf("Aviso: nao foi possivel salvar ranking em %s\n", ARQ_RANK);
        return;
    }

    // se arquivo estiver vazio, escreve cabeçalho
    fseek(f, 0, SEEK_END);
    long tam = ftell(f);
    if (tam == 0) {
        fprintf(f, "nome,pontos,total\n");
    }

    fprintf(f, "\"%s\",%d,%d\n", nome, pontos, total);
    fclose(f);
}

void mostrarRanking() {
    FILE *f = fopen(ARQ_RANK, "r");
    if (!f) {
        printf("\nAinda nao existe ranking.\n");
        return;
    }

    printf("\n===== RANKING (arquivo) =====\n");
    char linha[512];
    while (fgets(linha, sizeof(linha), f)) {
        printf("%s", linha);
    }
    fclose(f);
    printf("\n");
}

int main() {
    Questao questoes[MAX_PERG];
    int n = 0;

    if (!carregarQuestoes(questoes, &n)) {
        printf("Erro ao carregar questoes.\n");
        return 1;
    }

    if (n == 0) {
        printf("Nenhuma questao encontrada em %s\n", ARQ_PERG);
        return 0;
    }

    char nome[80];
    printf("===== QUIZ DE LOGICA =====\n");
    printf("Digite seu nome: ");
    fgets(nome, sizeof(nome), stdin);
    trimNovaLinha(nome);

    int pontos = 0;

    for (int i = 0; i < n; i++) {
        mostrarQuestao(&questoes[i], i + 1);

        char r;
        do {
            r = lerResposta();
            if (!respostaValida(r)) {
                printf("Resposta invalida. Use A, B, C ou D.\n");
            }
        } while (!respostaValida(r));

        if (r == questoes[i].correta) {
            printf("Correto!\n");
            pontos++;
        } else {
            printf("Errado. Correta: %c\n", questoes[i].correta);
        }
    }

    printf("\n===== RESULTADO =====\n");
    printf("%s: %d/%d\n", nome, pontos, n);

    salvarRanking(nome, pontos, n);
    printf("Ranking salvo em %s\n", ARQ_RANK);

    printf("\nDeseja ver o ranking agora? (S/N): ");
    char ver;
    scanf(" %c", &ver);
    ver = (char)toupper((unsigned char)ver);

    if (ver == 'S') {
        mostrarRanking();
    }

    return 0;
}
