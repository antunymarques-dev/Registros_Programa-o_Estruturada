/*
===================================================================================
  PROJETO: COLEÇÃO DE FILMES (C PURO)
  Versão didática compatível C89
  Arquivo: colecao_filmes.c
  Autor: Antuny Marques
===================================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

/* -------------------------------------------------------------------------------
   ESTRUTURA DE DADOS: Representa um filme salvo no arquivo binário
   Campos:
     titulo[100] - string
     genero[30]   - string
     ano          - int
     avaliacao    - float
     status       - char (' ' ativo, '*' excluído logicamente)
-------------------------------------------------------------------------------- */

typedef struct {
    char titulo[100];
    char genero[30];
    int ano;
    float avaliacao;
    char status;
} filme;

/* Protótipos */
void configurar_locale(void);
void limpaBuffer(void);
void ler_string(char *s, int tam);
int tamanho(FILE *arq);
void cadastrar(FILE *arq);
void consultar(FILE *arq);
void excluir(FILE *arq);
void gerar_arquivo_texto(FILE *arq);

/* limpaBuffer: descarta até '\n' ou EOF */
void limpaBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

/* ler_string: leitura segura com fgets + remoção de '\n' */
void ler_string(char *s, int tam) {
    fgets(s, tam, stdin);
    s[strcspn(s, "\n")] = '\0';
}

/* tamanho: retorna número de registros no arquivo */
int tamanho(FILE *arq) {
    long pos = ftell(arq);
    fseek(arq, 0, SEEK_END);
    long fim = ftell(arq);
    fseek(arq, pos, SEEK_SET);
    return (int)(fim / sizeof(filme));
}

/* cadastrar: adiciona um filme ao final do arquivo */
void cadastrar(FILE *arq) {
    filme f;
    char confirma;

    f.status = ' ';

    printf("\n=== CADASTRAR FILME ===\n");
    printf("Registro número: %d\n", tamanho(arq) + 1);

    printf("Título: ");
    ler_string(f.titulo, sizeof(f.titulo));

    printf("Gênero: ");
    ler_string(f.genero, sizeof(f.genero));

    printf("Ano: ");
    if (scanf("%d", &f.ano) != 1) {
        printf("Entrada inválida para ano. Cadastro cancelado.\n");
        limpaBuffer();
        return;
    }
    limpaBuffer();

    printf("Avaliação (0.0 - 10.0): ");
    if (scanf("%f", &f.avaliacao) != 1) {
        printf("Entrada inválida para avaliação. Cadastro cancelado.\n");
        limpaBuffer();
        return;
    }
    limpaBuffer();

    printf("Confirmar cadastro (s/n)? ");
    if (scanf("%c", &confirma) != 1) {
        printf("Entrada inválida. Cancelando cadastro.\n");
        limpaBuffer();
        return;
    }
    limpaBuffer();

    if (toupper(confirma) == 'S') {
        fseek(arq, 0, SEEK_END);
        fwrite(&f, sizeof(filme), 1, arq);
        fflush(arq);
        printf("Filme salvo com sucesso!\n");
    } else {
        printf("Cadastro cancelado.\n");
    }
}

/* consultar: exibe um registro pelo código (índice) */
void consultar(FILE *arq) {
    int nr;
    filme f;

    printf("\nInforme o código do filme: ");
    if (scanf("%d", &nr) != 1) {
        printf("Entrada inválida!\n");
        limpaBuffer();
        return;
    }
    limpaBuffer();

    int total = tamanho(arq);
    if (nr <= 0 || nr > total) {
        printf("Código inválido! Total = %d\n", total);
        return;
    }

    long pos = (long)(nr - 1) * sizeof(filme);
    if (fseek(arq, pos, SEEK_SET) != 0) {
        printf("[ERRO] fseek falhou.\n");
        return;
    }

    if (fread(&f, sizeof(filme), 1, arq) != 1) {
        printf("[ERRO] Falha ao ler registro.\n");
        return;
    }

    printf("\n=== FILME (CÓDIGO %d) ===\n", nr);
    if (f.status == '*') {
        printf("Status: EXCLUÍDO LOGICAMENTE\n");
    }
    printf("Título....: %s\n", f.titulo);
    printf("Gênero....: %s\n", f.genero);
    printf("Ano.......: %d\n", f.ano);
    printf("Avaliação.: %.1f\n", f.avaliacao);
}

/* excluir: exclusão lógica alterando o campo status */
void excluir(FILE *arq) {
    int nr;
    char confirma;
    filme f;

    printf("\nInforme o código do registro para excluir: ");
    if (scanf("%d", &nr) != 1) {
        printf("Entrada inválida!\n");
        limpaBuffer();
        return;
    }
    limpaBuffer();

    int total = tamanho(arq);
    if (nr <= 0 || nr > total) {
        printf("Código inválido.\n");
        return;
    }

    long pos_byte = (long)(nr - 1) * sizeof(filme);
    fseek(arq, pos_byte, SEEK_SET);
    if (fread(&f, sizeof(filme), 1, arq) != 1) {
        printf("Erro ao ler registro.\n");
        return;
    }

    if (f.status == '*') {
        printf("Registro já estava excluído.\n");
        return;
    }

    printf("\nConfirmar exclusão (s/n)? ");
    if (scanf("%c", &confirma) != 1) {
        printf("Entrada inválida. Cancelando exclusão.\n");
        limpaBuffer();
        return;
    }
    limpaBuffer();

    if (toupper(confirma) == 'S') {
        f.status = '*';
        fseek(arq, pos_byte, SEEK_SET);
        fwrite(&f, sizeof(filme), 1, arq);
        fflush(arq);
        printf("Registro excluído com sucesso!\n");
    } else {
        printf("Exclusão cancelada.\n");
    }
}

/* gerar_arquivo_texto: cria um .txt com todos os registros formatados */
void gerar_arquivo_texto(FILE *arq) {
    char nomearq[80];
    filme f;
    int i;
    int total;
    char status_str[12];

    printf("\nGerar Arquivo Texto\n");
    printf("Nome do arquivo (sem extensão): ");
    ler_string(nomearq, sizeof(nomearq));
    strcat(nomearq, ".txt");

    FILE *arqtxt = fopen(nomearq, "w");
    if (!arqtxt) {
        printf("Erro ao criar arquivo texto.\n");
        return;
    }

    fprintf(arqtxt, "RELATÓRIO COMPLETO DE FILMES\n\n");
    fprintf(arqtxt, "COD  %-40s %-15s %-6s %-9s STATUS\n", "TÍTULO", "GÊNERO", "ANO", "AVALIAÇÃO");
    fprintf(arqtxt, "----------------------------------------------------------------------------------------\n");

    total = tamanho(arq);
    for (i = 0; i < total; i++) {
        fseek(arq, i * sizeof(filme), SEEK_SET);
        fread(&f, sizeof(filme), 1, arq);

        if (f.status == '*')
            strcpy(status_str, "EXCLUIDO");
        else
            strcpy(status_str, "ATIVO");

        fprintf(arqtxt, "%03d %-40s %-15s %4d   %6.1f %s\n",
                i + 1,
                f.titulo,
                f.genero,
                f.ano,
                f.avaliacao,
                status_str);
    }

    fclose(arqtxt);
    printf("\nArquivo '%s' gerado com sucesso!\n", nomearq);
}

/* configurar_locale: tenta configurar locale para exibir acentos */
void configurar_locale(void) {
    #if defined(_WIN32)
    system("chcp 65001 > nul");
    #endif

    const char *locais[] = {"pt_BR.UTF-8", "pt_BR.utf8", "Portuguese_Brazil.1252", "Portuguese", ""};
    int i;
    for (i = 0; i < 5; i++) {
        const char *r = setlocale(LC_ALL, locais[i]);
        if (r != NULL) {
            printf("Locale ativo: %s\n", r);
            return;
        }
    }
    printf("Aviso: Locale não pôde ser configurado.\n");
}

/* main: loop principal e abertura/criação do arquivo binário */
int main(void) {
    configurar_locale();

    FILE *arq = fopen("filmes.dat", "r+b");
    if (!arq) {
        arq = fopen("filmes.dat", "w+b");
        if (!arq) {
            printf("Erro crítico ao abrir/criar arquivo de dados.\n");
            return 1;
        }
    }

    int op;
    do {
        system("cls || clear");
        printf("\n========= COLEÇÃO DE FILMES =========\n");
        printf("1. Cadastrar\n");
        printf("2. Consultar\n");
        printf("3. Gerar arquivo texto\n");
        printf("4. Excluir registro\n");
        printf("5. Sair\n");
        printf("--------------------------------------\n");
        printf("Total de registros: %d\n", tamanho(arq));
        printf("Opção: ");

        if (scanf("%d", &op) != 1) {
            printf("Digite um número válido.\n");
            limpaBuffer();
            continue;
        }
        limpaBuffer();

        switch (op) {
            case 1: cadastrar(arq); break;
            case 2: consultar(arq); break;
            case 3: gerar_arquivo_texto(arq); break;
            case 4: excluir(arq); break;
            case 5: printf("Fechando arquivo e saindo...\n"); break;
            default: printf("Opção inválida!\n");
        }

    } while (op != 5);

    fclose(arq);
    return 0;
}
