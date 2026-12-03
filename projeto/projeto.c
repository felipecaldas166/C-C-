#include <stdio.h>
#include <string.h>

/* =========================================================
   ESTRUTURA DE DADOS
   ========================================================= */

/* Modelo da ficha: cada campo é uma "linha" da solicitação */
typedef struct {
    int cod;               /* código da solicitação (0 = ficha removida) */
    char nome[50];         /* nome da pessoa solicitante */
    char matricula[15];    /* matrícula ou identificador (pode ficar vazio) */
    char faixaEtaria[10];  /* ex.: "18-25" */
    int tipo;              /* 1 a 6: Mobilidade, Visual, Auditiva... */
    char recurso[50];      /* recurso ou adaptação solicitada */
    char setor[30];        /* setor ou curso relacionado */
    int dia, mes, ano;     /* data de abertura */
    int prioridade;        /* 1 = Baixa, 2 = Média, 3 = Alta */
    int categorias[6];     /* 1 = marcada, 0 = não marcada (uma posição por categoria) */
    int status;            /* 1 a 5 (Recebida, Em análise, Em atendimento, Concluída, Indeferida) */
    char observacao[100];  /* observação sobre o andamento */
} nucleo;

FILE *pnucleo;      /* a "gaveta": o arquivo aberto (global, todas as funções veem) */
nucleo nucleoAux;   /* a "mesinha": a ficha que estamos lendo agora */

/* =========================================================
   PROTÓTIPOS (avisam ao compilador que estas funções existem)
   ========================================================= */
void abre_arquivo();
void espera_enter();
void inserir();
void editar();
void remover();
void listagem_geral();
void listagem_tipo();
void listagem_categoria();
void listagem_prioridade();
void listagem_status();
void indicadores();

/* =========================================================
   FUNÇÕES DE APOIO
   ========================================================= */

/* Abre o arquivo. Se ele não existir, cria um novo. */
void abre_arquivo() {
    /* "r+b": lê e escreve em arquivo binário, precisa existir */
    pnucleo = fopen("nucleo.dat", "r+b");
    if (pnucleo == NULL)
        /* "w+b": cria o arquivo vazio */
        pnucleo = fopen("nucleo.dat", "w+b");
}

/* Pausa a tela até o usuário apertar ENTER */
void espera_enter() {
    getchar();  /* come o ENTER que sobrou do scanf */
    printf("\nTecle ENTER para voltar ao menu...");
    getchar();  /* espera o ENTER de verdade */
}

/* =========================================================
   FUNÇÕES DO GRUPO (esqueletos: cada colega implementa a sua)
   ========================================================= */

void inserir() {
    /* Opção 1: Guilherme */
    printf("\nCadastro ainda nao implementado.\n");
    espera_enter();
}

void editar() {
    /* Opção 2: a implementar */
    printf("\nEdicao ainda nao implementada.\n");
    espera_enter();
}

void remover() {
    /* Opção 3: a implementar */
    printf("\nRemocao ainda nao implementada.\n");
    espera_enter();
}

void listagem_geral() {
    /* Opção 4: a implementar */
    printf("\nListagem geral ainda nao implementada.\n");
    espera_enter();
}

void listagem_tipo() {
    /* Opção 5: a implementar */
    printf("\nListagem por tipo ainda nao implementada.\n");
    espera_enter();
}

void listagem_categoria() {
    /* Opção 6: a implementar */
    printf("\nListagem por categoria ainda nao implementada.\n");
    espera_enter();
}

void listagem_prioridade() {
    /* Opção 7: a implementar */
    printf("\nListagem por prioridade ainda nao implementada.\n");
    espera_enter();
}

/* =========================================================
   FUNÇÃO 8: LISTAGEM POR STATUS (felipe)
   ========================================================= */
void listagem_status() {
    int escolha;                 /* status escolhido pelo usuário */
    int encontrou = 0;           /* contador: quantas fichas foram mostradas */

    /* Nomes dos status. A posição 0 fica vazia porque os status começam em 1. */
    char *nomesStatus[] = {"", "Recebida", "Em analise", "Em atendimento",
                           "Concluida", "Indeferida"};

    /* 1. Pergunta qual status mostrar */
    printf("\nEscolha o status:\n");
    printf("1-Recebida  2-Em analise  3-Em atendimento  4-Concluida  5-Indeferida\n");
    printf("Opcao: ");
    scanf("%d", &escolha);

    /* 2. Valida a entrada: precisa estar entre 1 e 5 */
    if (escolha < 1 || escolha > 5) {
        printf("\nStatus invalido!\n");
    } else {
        /* Cabeçalho da tabela. %-8s reserva 8 posições e alinha à esquerda. */
        printf("\n%-8s %-20s %-16s\n", "Codigo", "Solicitante", "Status");
        printf("----------------------------------------------\n");

        /* 3. Volta ao início do arquivo e lê uma ficha por vez */
        rewind(pnucleo);
        while (fread(&nucleoAux, sizeof(nucleo), 1, pnucleo) == 1) {
            /* 4. Mostra só as fichas válidas (cod != 0) com o status escolhido */
            if (nucleoAux.cod != 0 && nucleoAux.status == escolha) {
                printf("%-8d %-20s %-16s\n",
                       nucleoAux.cod,
                       nucleoAux.nome,
                       nomesStatus[nucleoAux.status]);
                encontrou++;
            }
        }

        /* 5. Se nenhuma ficha apareceu, avisa o usuário */
        if (encontrou == 0)
            printf("Nenhuma solicitacao com esse status.\n");
    }

    espera_enter();
}

/* =========================================================
   FUNÇÃO 9: INDICADORES (felipe)
   ========================================================= */
void indicadores() {
    int total = 0;          /* contador: todas as fichas válidas */
    int abertas = 0;        /* contador: status 1, 2 ou 3 */
    int concluidas = 0;     /* contador: status 4 */
    float percentual = 0.0; /* float, para o resultado ter casas decimais */

    /* 1. Percorre o arquivo inteiro, só contando (não imprime fichas) */
    rewind(pnucleo);
    while (fread(&nucleoAux, sizeof(nucleo), 1, pnucleo) == 1) {

        /* 2. Ignora fichas removidas (cod == 0) */
        if (nucleoAux.cod != 0) {
            total++;  /* toda ficha válida entra no total, inclusive as indeferidas */

            /* Em aberto: Recebida (1), Em análise (2) ou Em atendimento (3) */
            if (nucleoAux.status >= 1 && nucleoAux.status <= 3)
                abertas++;

            /* Concluída: status 4 */
            if (nucleoAux.status == 4)
                concluidas++;

            /* Status 5 (Indeferida) não entra em abertas nem em concluidas */
        }
    }

    /* 3. Calcula o percentual, protegendo contra divisão por zero.
          (float) converte o numerador antes da divisão, evitando que
          a conta seja feita entre inteiros (que jogaria fora a vírgula). */
    if (total > 0)
        percentual = (float)concluidas / total * 100;
    /* se total == 0, o percentual continua 0.0 */

    /* 4. Mostra o resultado */
    printf("\n========== INDICADORES ==========\n");
    printf("Total de solicitacoes......: %d\n", total);
    printf("Solicitacoes em aberto.....: %d\n", abertas);
    printf("Solicitacoes concluidas....: %d\n", concluidas);
    printf("Percentual de conclusao....: %.2f%%\n", percentual);
    printf("=================================\n");

    espera_enter();
}

/* =========================================================
   FUNÇÃO PRINCIPAL: MENU
   ========================================================= */
int main() {
    int op;   /* opção escolhida no menu */

    abre_arquivo();   /* abre (ou cria) o arquivo ao iniciar */

    do {
        printf("\n\n========== NUCLEO ACESSO INCLUSIVO ==========\n");
        printf(" 1 - Cadastrar solicitacao\n");
        printf(" 2 - Editar solicitacao\n");
        printf(" 3 - Remover solicitacao\n");
        printf(" 4 - Listagem geral\n");
        printf(" 5 - Listagem por tipo de necessidade\n");
        printf(" 6 - Listagem por categoria de atendimento\n");
        printf(" 7 - Listagem por prioridade\n");
        printf(" 8 - Listagem por status\n");
        printf(" 9 - Consultar indicadores\n");
        printf(" 0 - Sair\n");
        printf("=============================================\n");
        printf("Informe a opcao: ");
        scanf("%d", &op);

        /* Escolhe a função de acordo com a opção */
        switch (op) {
            case 1: inserir();              break;
            case 2: editar();               break;
            case 3: remover();              break;
            case 4: listagem_geral();       break;
            case 5: listagem_tipo();        break;
            case 6: listagem_categoria();   break;
            case 7: listagem_prioridade();  break;
            case 8: listagem_status();      break;  /* sua função */
            case 9: indicadores();          break;  /* sua função */
            case 0: printf("\nEncerrando o sistema...\n"); break;
            default: printf("\nOpcao invalida!\n"); break;
        }

    } while (op != 0);   /* repete o menu até o usuário escolher sair */

    fclose(pnucleo);     /* fecha o arquivo ao sair */
    return 0;
}