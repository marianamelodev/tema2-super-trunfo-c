/*
 * Tema 2 — Super Trunfo em C: Fundamentos e Técnicas Avançadas (Consolidado)
 * Níveis: Novato, Aventureiro e Mestre — em UM ÚNICO arquivo, com menu.
 *
 * Fontes do enunciado (PDF):
 * - Nível Novato: cadastrar DUAS cartas (ler do teclado) e EXIBIR os dados formatados.
 * - Nível Aventureiro: manter o cadastro e calcular/exibir Densidade (pop/area) e PIB per capita (pib/pop).
 * - Nível Mestre: além do anterior, calcular "Super Poder" e COMPARAR atributo por atributo,
 *                 lembrando que Densidade: MENOR vence; demais (incluindo Super Poder): MAIOR vence.
 *
 * Observação: Este programa é didático. Não há validação robusta de entradas.
 */

#include <stdio.h>

/* -----------------------------
   Estrutura simples para a carta
   ----------------------------- */
typedef struct {
    char estado;           /* 'A'..'H' */
    char codigo[4];        /* ex.: "A01" */
    char cidade[50];       /* nome */
    int  populacao;        /* hab */
    float area;            /* km2 */
    float pib;             /* bilhoes R$ */
    int  pontos;           /* pontos turisticos */
} Carta;

/* ------------------------------------------
   Funções utilitárias de leitura e impressão
   ------------------------------------------ */
static void lerCarta(Carta* c, int idx) {
    printf("=== Cadastro da Carta %d ===\n", idx);
    printf("Estado (A-H): ");
    scanf(" %c", &c->estado);

    printf("Codigo (ex.: A01): ");
    scanf(" %3s", c->codigo);

    printf("Nome da Cidade: ");
    scanf(" %49[^\n]", c->cidade);

    printf("Populacao (inteiro): ");
    scanf(" %d", &c->populacao);

    printf("Area (km2, float): ");
    scanf(" %f", &c->area);

    printf("PIB (bilhoes R$, float): ");
    scanf(" %f", &c->pib);

    printf("Pontos Turisticos (inteiro): ");
    scanf(" %d", &c->pontos);

    printf("\n");
}

static void imprimirCartaBasica(const Carta* c, int idx) {
    /* Impressão básica conforme exemplo do nível novato */
    printf("Carta %d:\n", idx);
    printf("Estado: %c\n", c->estado);
    printf("Codigo: %s\n", c->codigo);
    printf("Nome da Cidade: %s\n", c->cidade);
    printf("Populacao: %d\n", c->populacao);
    /* '²' pode variar no terminal; aqui uso 'km' + 178 */
    printf("Area: %.2f km%c\n", c->area, 178);
    printf("PIB: %.2f bilhoes de reais\n", c->pib);
    printf("Numero de Pontos Turisticos: %d\n", c->pontos);
}

static float densidade(const Carta* c) {
    return (float)c->populacao / c->area;
}
static float pib_per_capita(const Carta* c) {
    return c->pib / (float)c->populacao; /* unidade: bilhoes por habitante */
}
static float inverso_densidade(const Carta* c) {
    float d = densidade(c);
    return (d == 0.0f) ? 0.0f : (1.0f / d);
}
static float super_poder(const Carta* c) {
    /* Soma todos os atributos numéricos citados no PDF:
       populacao, area, pib, pontos, pib per capita e inverso da densidade */
    float soma = 0.0f;
    soma += (float)c->populacao;
    soma += c->area;
    soma += c->pib;
    soma += (float)c->pontos;
    soma += pib_per_capita(c);
    soma += inverso_densidade(c);
    return soma;
}

/* -------------------------
   NÍVEL NOVATO (exibição)
   ------------------------- */
static void executar_novato(void) {
    Carta c1, c2;

    printf("=== NÍVEL NOVATO ===\n\n");
    lerCarta(&c1, 1);
    /* limpar \n pendente do buffer antes de ler strings subsequentes */
    int ch; while ((ch = getchar()) != '\n' && ch != EOF) {}

    lerCarta(&c2, 2);
    while ((ch = getchar()) != '\n' && ch != EOF) {}

    printf("\n--- Saida (Nivel Novato) ---\n");
    imprimirCartaBasica(&c1, 1);
    printf("\n");
    imprimirCartaBasica(&c2, 2);
    printf("\n");
}

/* -------------------------------------------
   NÍVEL AVENTUREIRO (derivadas e exibição)
   ------------------------------------------- */
static void executar_aventureiro(void) {
    Carta c1, c2;

    printf("=== NÍVEL AVENTUREIRO ===\n\n");
    lerCarta(&c1, 1);
    int ch; while ((ch = getchar()) != '\n' && ch != EOF) {}
    lerCarta(&c2, 2);
    while ((ch = getchar()) != '\n' && ch != EOF) {}

    float dens1 = densidade(&c1);
    float dens2 = densidade(&c2);
    float pc1   = pib_per_capita(&c1);
    float pc2   = pib_per_capita(&c2);

    printf("\n--- Saida (Nivel Aventureiro) ---\n");
    imprimirCartaBasica(&c1, 1);
    printf("Densidade Populacional: %.6f hab/km%c\n", dens1, 178);
    printf("PIB per Capita: %.10f bilhoes/hab\n", pc1);
    printf("\n");
    imprimirCartaBasica(&c2, 2);
    printf("Densidade Populacional: %.6f hab/km%c\n", dens2, 178);
    printf("PIB per Capita: %.10f bilhoes/hab\n", pc2);
    printf("\n");
}

/* -------------------------------------------------------------
   NÍVEL MESTRE (comparações + Super Poder)
   ------------------------------------------------------------- */
static void executar_mestre(void) {
    Carta c1, c2;

    printf("=== NÍVEL MESTRE ===\n\n");
    lerCarta(&c1, 1);
    int ch; while ((ch = getchar()) != '\n' && ch != EOF) {}
    lerCarta(&c2, 2);
    while ((ch = getchar()) != '\n' && ch != EOF) {}

    float dens1 = densidade(&c1);
    float dens2 = densidade(&c2);
    float pc1   = pib_per_capita(&c1);
    float pc2   = pib_per_capita(&c2);
    float sp1   = super_poder(&c1);
    float sp2   = super_poder(&c2);

    /* Comparações (1 = Carta 1 venceu; 0 = Carta 2 venceu; empate indicado) */
    int r_pop  = (c1.populacao > c2.populacao) ? 1 : 0;
    int r_area = (c1.area      > c2.area)      ? 1 : 0;
    int r_pib  = (c1.pib       > c2.pib)       ? 1 : 0;
    int r_pts  = (c1.pontos    > c2.pontos)    ? 1 : 0;
    int r_dens = (dens1 < dens2) ? 1 : 0; /* menor vence */
    int r_pc   = (pc1   > pc2)   ? 1 : 0;
    int r_sp   = (sp1   > sp2)   ? 1 : 0;

    printf("\n--- Saida (Nivel Mestre) ---\n");
    printf("Comparacao de Cartas:\n");
    if (c1.populacao == c2.populacao)
        printf("Populacao: Empate (0)\n");
    else
        printf("Populacao: Carta %d venceu (%d)\n", r_pop ? 1 : 2, r_pop);

    if (c1.area == c2.area)
        printf("Area: Empate (0)\n");
    else
        printf("Area: Carta %d venceu (%d)\n", r_area ? 1 : 2, r_area);

    if (c1.pib == c2.pib)
        printf("PIB: Empate (0)\n");
    else
        printf("PIB: Carta %d venceu (%d)\n", r_pib ? 1 : 2, r_pib);

    if (c1.pontos == c2.pontos)
        printf("Pontos Turisticos: Empate (0)\n");
    else
        printf("Pontos Turisticos: Carta %d venceu (%d)\n", r_pts ? 1 : 2, r_pts);

    if (dens1 == dens2)
        printf("Densidade Populacional: Empate (0)\n");
    else
        printf("Densidade Populacional: Carta %d venceu (%d)\n", r_dens ? 1 : 2, r_dens);

    if (pc1 == pc2)
        printf("PIB per Capita: Empate (0)\n");
    else
        printf("PIB per Capita: Carta %d venceu (%d)\n", r_pc ? 1 : 2, r_pc);

    if (sp1 == sp2)
        printf("Super Poder: Empate (0)\n");
    else
        printf("Super Poder: Carta %d venceu (%d)\n", r_sp ? 1 : 2, r_sp);

    /* Opcional: exibir valores calculados para auditoria */
    printf("\n[Auditoria de valores]\n");
    printf("Carta 1 (%s): dens=%.6f, pc=%.10f, super=%.6f\n", c1.cidade, dens1, pc1, sp1);
    printf("Carta 2 (%s): dens=%.6f, pc=%.10f, super=%.6f\n", c2.cidade, dens2, pc2, sp2);
    printf("\n");
}

/* --------------
   MENU principal
   -------------- */
static void menu(void) {
    printf("==============================================\n");
    printf("TEMA 2 — SUPER TRUNFO (Consolidado)\n");
    printf("Selecione uma opcao:\n");
    printf("  1) Executar Nível Novato (cadastrar e exibir)\n");
    printf("  2) Executar Nível Aventureiro (derivadas e exibir)\n");
    printf("  3) Executar Nível Mestre (comparar + super poder)\n");
    printf("  4) Executar TODOS os níveis (em ordem)\n");
    printf("  0) Sair\n");
    printf("Opcao: ");
}

int main(void) {
    int opcao = -1;
    do {
        menu();
        if (scanf("%d", &opcao) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            opcao = -1;
            printf("\nEntrada invalida. Tente novamente.\n\n");
            continue;
        }
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF) {}

        printf("\n");
        if (opcao == 1) {
            executar_novato();
        } else if (opcao == 2) {
            executar_aventureiro();
        } else if (opcao == 3) {
            executar_mestre();
        } else if (opcao == 4) {
            executar_novato();
            executar_aventureiro();
            executar_mestre();
        } else if (opcao == 0) {
            printf("Encerrando. Obrigado!\n");
        } else {
            printf("Opcao invalida. Tente novamente.\n");
        }

        if (opcao != 0) {
            printf("Retornando ao menu...\n\n");
        }
    } while (opcao != 0);

    return 0;
}
