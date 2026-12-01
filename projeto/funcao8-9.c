#include <stdio.h>
#include <string.h>

// ==========================================
// PROTOTIPOS
// ==========================================

void abre_arquivo(void);
void inserir(void);
void em_desenvolvimento(void);
void listagem_status(void);
void indicadores(void);

// ==========================================
// STRUCT
// ==========================================

typedef struct {
    int cod;          // codigo da solicitacao (0 = ficha removida)
    char nome[100];
    int matricula;
    int status;       // 1 a 5
} Solicitacao;

// ==========================================
// VARIAVEIS GLOBAIS
// ==========================================

FILE *arquivoSolicitacoes;   // "gaveta": o arquivo aberto
Solicitacao solicite;        // variavel usada no cadastro

// ==========================================
// ABRIR ARQUIVO
// Abre o arquivo existente ou cria um novo, se ele nao existir.
// ==========================================

void abre_arquivo(void) {
    // tenta abrir um arquivo existente; se nao existir, cria um novo
    arquivoSolicitacoes = fopen("solicitacoes.dat", "r+b");

    if (arquivoSolicitacoes == NULL) {
        arquivoSolicitacoes = fopen("solicitacoes.dat", "w+b");
    }
}

// ==========================================
// CADASTRO (opcao 1)
// Lê os dados de uma nova solicitacao e grava no fim do arquivo.
// ==========================================

void inserir(void) {

    printf("\n=== CADASTRO DE SOLICITACAO ===\n");

    printf("Codigo: ");
    scanf("%d", &solicite.cod);
    getchar();

    printf("Nome: ");
    fgets(solicite.nome, 100, stdin);
    solicite.nome[strcspn(solicite.nome, "\n")] = '\0';

    printf("Matricula: ");
    scanf("%d", &solicite.matricula);

    printf("Status (1 a 5): ");
    scanf("%d", &solicite.status);

    fseek(arquivoSolicitacoes, 0, SEEK_END);

    fwrite(&solicite, sizeof(Solicitacao), 1, arquivoSolicitacoes);

    printf("\nCadastro realizado com sucesso!\n");
}

// ==========================================
// PLACEHOLDER
// Usada pelas opcoes que ainda nao foram implementadas.
// ==========================================

void em_desenvolvimento(void) {
    printf("\nEsta opcao ainda esta em desenvolvimento.\n");
    getchar();
    printf("\nTecle ENTER para voltar ao menu...");
    getchar();
}

// ==========================================
// LISTAGEM POR STATUS (opcao 8)
// Pede um status ao usuario e mostra as solicitacoes validas com esse status.
// ==========================================

void listagem_status(void) {
    int escolha;
    int encontrou = 0;     // contador de fichas mostradas
    Solicitacao lida;      // "mesinha" local para ler cada ficha

    // posicao 0 vazia, porque os status comecam em 1
    char *nomesStatus[] = {"", "Recebida", "Em analise", "Em atendimento",
                           "Concluida", "Indeferida"};

    printf("\n=== LISTAGEM POR STATUS ===\n");
    printf("1-Recebida  2-Em analise  3-Em atendimento  4-Concluida  5-Indeferida\n");
    printf("Escolha o status: ");
    scanf("%d", &escolha);

    if (escolha < 1 || escolha > 5) {
        printf("\nStatus invalido!\n");
    } else {
        printf("\n%-8s %-30s %-18s\n", "Codigo", "Solicitante", "Status");
        printf("------------------------------------------------------------\n");

        rewind(arquivoSolicitacoes);   // volta a primeira ficha
        while (fread(&lida, sizeof(Solicitacao), 1, arquivoSolicitacoes) == 1) {
            // mostra so as fichas validas (cod != 0) com o status escolhido
            if (lida.cod != 0 && lida.status == escolha) {
                printf("%-8d %-30s %-18s\n", lida.cod, lida.nome, nomesStatus[lida.status]);
                encontrou++;
            }
        }

        if (encontrou == 0)
            printf("Nenhuma solicitacao com esse status.\n");
    }

    getchar();   // come o ENTER que sobrou do scanf
    printf("\nTecle ENTER para voltar ao menu...");
    getchar();   // espera o ENTER de verdade
}

// ==========================================
// INDICADORES (opcao 9)
// Conta o total, as abertas e as concluidas, e calcula o percentual de conclusao.
// ==========================================

void indicadores(void) {
    Solicitacao lida;
    int total = 0;          // todas as fichas validas
    int abertas = 0;        // status 1, 2 ou 3
    int concluidas = 0;     // status 4
    float percentual = 0.0;

    rewind(arquivoSolicitacoes);
    while (fread(&lida, sizeof(Solicitacao), 1, arquivoSolicitacoes) == 1) {
        if (lida.cod != 0) {                 // ignora fichas removidas
            total++;
            if (lida.status == 1 || lida.status == 2 || lida.status == 3)
                abertas++;
            if (lida.status == 4)
                concluidas++;
            // status 5 (Indeferida): entra no total, fora de abertas e concluidas
        }
    }

    // (float) evita a divisao inteira; o if evita divisao por zero
    if (total > 0)
        percentual = (float)concluidas / total * 100;

    printf("\n=== INDICADORES ===\n");
    printf("Total de solicitacoes......: %d\n", total);
    printf("Solicitacoes em aberto.....: %d\n", abertas);
    printf("Solicitacoes concluidas....: %d\n", concluidas);
    printf("Percentual de conclusao....: %.2f%%\n", percentual);

    getchar();
    printf("\nTecle ENTER para voltar ao menu...");
    getchar();
}

// ==========================================
// PROGRAMA PRINCIPAL
// Abre o arquivo, mostra o menu e chama a funcao da opcao escolhida
// ate o usuario escolher 0 (sair).
// ==========================================

int main(void) {

    int op;

    abre_arquivo();

    if (arquivoSolicitacoes == NULL) {
        printf("Erro ao abrir arquivo!\n");
        return 1;
    }

    do {

        printf("\n====================================");
        printf("\n       NUCLEO ACESSO INCLUSIVO");
        printf("\n====================================");
        printf("\n1 - Cadastrar solicitacao");
        printf("\n2 - Editar solicitacao");
        printf("\n3 - Remover solicitacao");
        printf("\n4 - Listagem geral");
        printf("\n5 - Listagem por tipo de necessidade");
        printf("\n6 - Listagem por categoria de atendimento");
        printf("\n7 - Listagem por prioridade");
        printf("\n8 - Listagem por status");
        printf("\n9 - Consultar indicadores");
        printf("\n0 - Sair");
        printf("\n====================================");

        printf("\nEscolha uma opcao: ");
        scanf("%d", &op);

        switch (op) {

            case 1:
                inserir();
                break;

            case 2:
            case 3:
            case 4:
            case 5:
            case 6:
            case 7:
                em_desenvolvimento();
                break;

            case 8:
                listagem_status();
                break;

            case 9:
                indicadores();
                break;

            case 0:
                printf("\nEncerrando programa...\n");
                break;

            default:
                printf("\nOpcao invalida!\n");
                break;
        }

    } while (op != 0);

    fclose(arquivoSolicitacoes);

    return 0;
}