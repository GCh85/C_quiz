/*
 * Trabalho realizado por:
 *
 * Gonçalo Chora
 * José Candido
 * Luiz Pereira
 * Rafael Lopes
 *
 */

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PERGUNTAS 500
#define MAX_OPCOES 3
#define MAX_TEXTO_PERGUNTA 128
#define MAX_TEXTO_OPCAO 64
#define MAX_NOME 4
#define MAX_RANKING 10

struct Pergunta {
    char texto[MAX_TEXTO_PERGUNTA];
    char opcoes[MAX_OPCOES][MAX_TEXTO_OPCAO];
    int correta;
    int dificuldade;
};

struct Jogador {
    char nome[MAX_NOME];
    int pontuacao;
};

struct Pergunta perguntas[MAX_PERGUNTAS];
int totalPerguntas = 0;
struct Jogador ranking[MAX_RANKING];
int totalRanking = 0;

void atualizarRanking(struct Jogador jogador);
void mostrarRanking();

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void mostrarMenu() {
    printf("\n===== MENU QUIZ =====\n");
    printf("1. Jogar\n");
    printf("2. Ver ranking\n");
    printf("3. Adicionar pergunta\n");
    printf("4. Ver perguntas\n");
    printf("5. Apagar perguntas\n");
    printf("6. Importar perguntas (.txt)\n");
    printf("0. Sair\n");
}

int lerInt(const char *msg, int min, int max) {
    int valor;
    char buffer[16];
    do {
        printf("%s", msg);
        fgets(buffer, sizeof(buffer), stdin);
        valor = atoi(buffer);
        if (valor < min || valor > max) {
            printf("Valor invalido. Tente novamente.\n");
        }
    } while (valor < min || valor > max);
    return valor;
}

void identificarJogador(struct Jogador *jogador) {
    char temp[MAX_NOME+8];
    int valido = 0;
    do {
        printf("\nNickname (3 letras): ");
        fgets(temp, sizeof(temp), stdin);
        temp[strcspn(temp, "\n")] = '\0';
        if (strlen(temp) == 3) {
            for (int i = 0; i < 3; i++) jogador->nome[i] = toupper(temp[i]);
            jogador->nome[3] = '\0';
            valido = 1;
        } else {
            printf("O nickname deve ter exatamente 3 letras!\n");
        }
    } while (!valido);
    jogador->pontuacao = 0;
}

void guardarPerguntas() {
    FILE *f = fopen("perguntas.bin", "wb");
    if (!f) return;
    fwrite(&totalPerguntas, sizeof(int), 1, f);
    fwrite(perguntas, sizeof(struct Pergunta), totalPerguntas, f);
    fclose(f);
}

void carregarPerguntas() {
    FILE *f = fopen("perguntas.bin", "rb");
    if (!f) return;
    fread(&totalPerguntas, sizeof(int), 1, f);
    fread(perguntas, sizeof(struct Pergunta), totalPerguntas, f);
    fclose(f);
}

void guardarRanking() {
    FILE *f = fopen("ranking.bin", "wb");
    if (!f) return;
    fwrite(&totalRanking, sizeof(int), 1, f);
    fwrite(ranking, sizeof(struct Jogador), totalRanking, f);
    fclose(f);
}

void carregarRanking() {
    FILE *f = fopen("ranking.bin", "rb");
    if (!f) return;
    fread(&totalRanking, sizeof(int), 1, f);
    fread(ranking, sizeof(struct Jogador), totalRanking, f);
    fclose(f);
}

void adicionarPergunta() {
    if (totalPerguntas >= MAX_PERGUNTAS) {
        printf("Limite de perguntas atingido!\n");
        return;
    }
    struct Pergunta p;
    printf("\nTexto da pergunta: ");
    fgets(p.texto, sizeof(p.texto), stdin);
    p.texto[strcspn(p.texto, "\n")] = '\0';
    for (int i = 0; i < MAX_OPCOES; i++) {
        printf("Opcao %d: ", i+1);
        fgets(p.opcoes[i], sizeof(p.opcoes[i]), stdin);
        p.opcoes[i][strcspn(p.opcoes[i], "\n")] = '\0';
    }
    p.correta = lerInt("Numero da opcao correta (1-3): ", 1, 3) - 1;
    printf("Dificuldade (1=facil, 2=medio, 3=dificil): ");
    p.dificuldade = lerInt("", 1, 3);
    perguntas[totalPerguntas] = p;
    totalPerguntas++;
    guardarPerguntas();
    printf("Pergunta submetida!\n");
}

void jogarQuiz(struct Jogador *jogador) {
    int perguntasSelecionadas[20];
    int usadas[MAX_PERGUNTAS] = {0};
    int totalSelecionadas = 0;
    jogador->pontuacao = 0;
    // Selecionar 20 perguntas aleatórias
    srand((unsigned int)time(NULL));
    while (totalSelecionadas < 20 && totalSelecionadas < totalPerguntas) {
        int idx = rand() % totalPerguntas;
        if (!usadas[idx]) {
            perguntasSelecionadas[totalSelecionadas] = idx;
            usadas[idx] = 1;
            totalSelecionadas++;
        }
    }
    for (int i = 0; i < totalSelecionadas; i++) {
        int pidx = perguntasSelecionadas[i];
        printf("\nPergunta %d de %d (%s): %s\n", i+1, totalSelecionadas,
            perguntas[pidx].dificuldade==1?"Facil":(perguntas[pidx].dificuldade==2?"Medio":"Dificil"),
            perguntas[pidx].texto);
        for (int j = 0; j < MAX_OPCOES; j++) {
            printf("Opcao %d: %s\n", j+1, perguntas[pidx].opcoes[j]);
        }
        int resposta = lerInt("Resposta (1-3): ", 1, 3) - 1;
        if (resposta == perguntas[pidx].correta) {
            int pontos = perguntas[pidx].dificuldade * 10;
            printf("Certo! +%d pontos\n", pontos);
            jogador->pontuacao += pontos;
        } else {
            printf("Errado! A resposta correta era: Opcao %d: %s\n", perguntas[pidx].correta+1, perguntas[pidx].opcoes[perguntas[pidx].correta]);
        }
    }
    printf("\nPontuacao final: %d\n", jogador->pontuacao);
    atualizarRanking(*jogador);
    printf("\nRanking atualizado:\n");
    mostrarRanking();
}

void mostrarRanking() {
    // Ordenar ranking por pontuação decrescente
    for (int i = 0; i < totalRanking-1; i++) {
        for (int j = i+1; j < totalRanking; j++) {
            if (ranking[j].pontuacao > ranking[i].pontuacao) {
                struct Jogador temp = ranking[i];
                ranking[i] = ranking[j];
                ranking[j] = temp;
            }
        }
    }
    printf("\n==== RANKING ====");
    for (int i = 0; i < totalRanking; i++) {
        printf("\n%d. %s - %d pontos", i+1, ranking[i].nome, ranking[i].pontuacao);
    }
    printf("\n");
}

void atualizarRanking(struct Jogador jogador) {
    if (totalRanking < MAX_RANKING) {
        ranking[totalRanking] = jogador;
        totalRanking++;
    } else {
        int min = 0;
        for (int i = 1; i < MAX_RANKING; i++) {
            if (ranking[i].pontuacao < ranking[min].pontuacao) min = i;
        }
        if (jogador.pontuacao > ranking[min].pontuacao) {
            ranking[min] = jogador;
        }
    }
    for (int i = 0; i < totalRanking-1; i++) {
        for (int j = i+1; j < totalRanking; j++) {
            if (ranking[j].pontuacao > ranking[i].pontuacao) {
                struct Jogador temp = ranking[i];
                ranking[i] = ranking[j];
                ranking[j] = temp;
            }
        }
    }
    guardarRanking();
}

void importarPerguntasTXT() {
    FILE *f = fopen("perguntas.txt", "r");
    if (!f) {
        printf("Ficheiro perguntas.txt nao encontrado!\n");
        return;
    }
    char linha[256];
    while (fgets(linha, sizeof(linha), f) && totalPerguntas < MAX_PERGUNTAS) {
        struct Pergunta p;
        strcpy(p.texto, linha);
        p.texto[strcspn(p.texto, "\n")] = '\0';
        for (int i = 0; i < MAX_OPCOES; i++) {
            if (!fgets(p.opcoes[i], sizeof(p.opcoes[i]), f)) break;
            p.opcoes[i][strcspn(p.opcoes[i], "\n")] = '\0';
        }
        if (!fgets(linha, sizeof(linha), f)) break;
        p.correta = atoi(linha) - 1;
        if (!fgets(linha, sizeof(linha), f)) break;
        p.dificuldade = atoi(linha);
        perguntas[totalPerguntas] = p;
        totalPerguntas++;
    }
    fclose(f);
    guardarPerguntas();
    printf("Perguntas importadas do TXT!\n");
}

/*
 * Layout do ficheiro perguntas.txt:
 *
 * Linha 1: Texto da pergunta.
 * Linha 2: Texto da Opção 1.
 * Linha 3: Texto da Opção 2.
 * Linha 4: Texto da Opção 3.
 * Linha 5: Número da opção correta (1, 2 ou 3).
 * Linha 6: Nível de dificuldade (1 para Fácil, 2 para Médio, 3 para Difícil).
 *
 */

void verPerguntas() {
    if (totalPerguntas == 0) {
        printf("Nenhuma pergunta submetida!\n");
        return;
    }
    for (int i = 0; i < totalPerguntas; i++) {
        printf("\nPergunta %d: %s\n", i+1, perguntas[i].texto);
        for (int j = 0; j < MAX_OPCOES; j++) {
            printf("  Opcao %d: %s\n", j+1, perguntas[i].opcoes[j]);
        }
        printf("  Correta: Opcao %d\n", perguntas[i].correta+1);
        printf("  Dificuldade: %s\n", perguntas[i].dificuldade==1?"Facil":(perguntas[i].dificuldade==2?"Medio":"Dificil"));
    }
}

void apagarPerguntas() {
    if (totalPerguntas == 0) {
        printf("Nao existem perguntas para eliminar!\n");
        return;
    }
    verPerguntas();
    int num = lerInt("Indique o numero da pergunta a eliminar: ", 1, totalPerguntas);
    for (int i = num-1; i < totalPerguntas-1; i++) {
        perguntas[i] = perguntas[i+1];
    }
    totalPerguntas--;
    guardarPerguntas();
    printf("Pergunta eliminada!\n");
}

int main() {
    int opcao;
    struct Jogador jogador;
    carregarPerguntas();
    carregarRanking();
    do {
        mostrarMenu();
        opcao = lerInt("Escolha uma opcao: ", 0, 6);
        switch(opcao) {
            case 1:
                if (totalPerguntas == 0) {
                    printf("Nao existem perguntas submetidas!\nUtilize a opcao 3 para adicionar perguntas ou a opcao 6 para importar perguntas.\n");
                    break;
                }
                identificarJogador(&jogador);
                jogarQuiz(&jogador);
                break;
            case 2:
                mostrarRanking();
                break;
            case 3:
                adicionarPergunta();
                break;
            case 4:
                verPerguntas();
                break;
            case 5:
                apagarPerguntas();
                break;
            case 6:
                importarPerguntasTXT();
                break;
            case 0:
                printf("A sair...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
    return 0;
}