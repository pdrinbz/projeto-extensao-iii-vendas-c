/* ============================================================================
 * PROJETO DE EXTENSÃO II - CIÊNCIA DA COMPUTAÇÃO - UVA (2026/1)
 * Título: Sistema de Registro de Vendas de Loja de Varejo com Relatórios Gerenciais
 * Equipe: Pedro Beserra Moura, Luis Felipe Gomes de Almeida, Felipe Henriques Sodré, 
 * Nicole Gonçalves Moulin, César Vinícius Ferreira Cardoso, Paulo Victor Mariano, 
 * João Gabriel Villar Pinto, Gabriely Almeida.
 * Disciplina: Algoritmos e Laboratório de Programação
 * ============================================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VENDAS_DIA 50
#define TAXA_DEVOLUCAO 20.00
#define QTD_MESES 12

// 1. ESTRUTURAS DE DADOS (STRUCTS)
typedef struct {
    char nome[50];
    char cpf[15];
} Cliente;

typedef struct {
    int codigo;
    char descricao[50];
    float precoUnitario;
    int quantidade;
    int qtdDevolucoesAnteriores; // Para controle da regra de negócio
    float taxaAplicada;
    float valorTotalItem;
    Cliente cliente;
} Venda;

typedef struct {
    int numeroMes;
    char nomeMes[20];
    float faturamento;
} MesFaturamento;

// 2. PROTÓTIPOS DAS FUNÇÕES
void exibirMenu();
void limparBuffer();
int registrarVenda(Venda vendas[], int indiceAtual);
void relatorioDiario(Venda vendas[], int totalVendas);
void relatorioMensal(MesFaturamento meses[]);
void relatorioAnual(MesFaturamento meses[]);
void ordenarFaturamentoDecrescente(MesFaturamento meses[], int tamanho);
void simularDadosMensais(MesFaturamento meses[]);

// 3. FUNÇÃO PRINCIPAL
int main() {
    Venda vendasDia[MAX_VENDAS_DIA]; // Array para as 50 vendas diárias
    MesFaturamento faturamentoAnual[QTD_MESES]; // Array para os 12 meses
    
    int opcao = 0;
    int totalVendasRegistradas = 0;

    // Inicializa dados simulados para os relatórios mensais e anuais
    simularDadosMensais(faturamentoAnual);

    do {
        exibirMenu();
        scanf("%d", &opcao);
        limparBuffer();

        switch(opcao) {
            case 1:
                if (totalVendasRegistradas < MAX_VENDAS_DIA) {
                    int continuou = registrarVenda(vendasDia, totalVendasRegistradas);
                    if(continuou) totalVendasRegistradas++;
                } else {
                    printf("\n[AVISO] Limite de %d vendas diarias atingido!\n", MAX_VENDAS_DIA);
                }
                break;
            case 2:
                relatorioDiario(vendasDia, totalVendasRegistradas);
                break;
            case 3:
                relatorioMensal(faturamentoAnual);
                break;
            case 4:
                relatorioAnual(faturamentoAnual);
                break;
            case 0:
                printf("\nEncerrando o sistema. Obrigado!\n");
                break;
            default:
                printf("\n[ERRO] Opcao invalida!\n");
        }
    } while (opcao != 0);

    return 0;
}

// 4. IMPLEMENTAÇÃO DAS FUNÇÕES

void exibirMenu() {
    printf("\n======================================================\n");
    printf("        SISTEMA GERENCIAL DE VENDAS VAREJO            \n");
    printf("======================================================\n");
    printf("1. Registrar Nova Venda (Max: %d/dia)\n", MAX_VENDAS_DIA);
    printf("2. Gerar Relatorio Diario\n");
    printf("3. Gerar Relatorio Mensal\n");
    printf("4. Gerar Relatorio Anual (Ordenado por Faturamento)\n");
    printf("0. Sair\n");
    printf("Escolha uma opcao: ");
}

void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

int registrarVenda(Venda vendas[], int indice) {
    printf("\n--- REGISTRO DE VENDA (%d de %d) ---\n", indice + 1, MAX_VENDAS_DIA);
    
    // Dados do Cliente
    printf("Nome do Cliente: ");
    fgets(vendas[indice].cliente.nome, 50, stdin);
    vendas[indice].cliente.nome[strcspn(vendas[indice].cliente.nome, "\n")] = '\0';
    
    printf("CPF do Cliente: ");
    fgets(vendas[indice].cliente.cpf, 15, stdin);
    vendas[indice].cliente.cpf[strcspn(vendas[indice].cliente.cpf, "\n")] = '\0';

    // Dados do Produto
    printf("Codigo do Produto: ");
    scanf("%d", &vendas[indice].codigo);
    limparBuffer();
    
    printf("Descricao do Produto: ");
    fgets(vendas[indice].descricao, 50, stdin);
    vendas[indice].descricao[strcspn(vendas[indice].descricao, "\n")] = '\0';
    
    printf("Preco Unitario (R$): ");
    scanf("%f", &vendas[indice].precoUnitario);
    
    printf("Quantidade: ");
    scanf("%d", &vendas[indice].quantidade);
    
    // Regra de Negócio: Taxa de devolução
    printf("Este item ja foi devolvido por este cliente antes? (0 - Nao, 1 - Uma vez, 2 - Duas vezes ou mais): ");
    scanf("%d", &vendas[indice].qtdDevolucoesAnteriores);

    vendas[indice].taxaAplicada = 0.0;
    
    // Se o item está sendo devolvido pela segunda vez (ou seja, já tem 1 devolução anterior e essa é a segunda)
    if (vendas[indice].qtdDevolucoesAnteriores >= 1) {
        vendas[indice].taxaAplicada = TAXA_DEVOLUCAO;
        printf("\n[ALERTA] Regra de Negocio: Taxa de transporte de R$ %.2f aplicada devido a segunda devolucao!\n", TAXA_DEVOLUCAO);
    }

    // Cálculo do valor total do item
    vendas[indice].valorTotalItem = (vendas[indice].precoUnitario * vendas[indice].quantidade) + vendas[indice].taxaAplicada;

    printf("\nVenda registrada com sucesso! Valor Total do Item: R$ %.2f\n", vendas[indice].valorTotalItem);
    return 1;
}

void relatorioDiario(Venda vendas[], int totalVendas) {
    printf("\n======================================================\n");
    printf("                   RELATORIO DIARIO                   \n");
    printf("======================================================\n");
    
    if (totalVendas == 0) {
        printf("Nenhum pedido registrado no dia de hoje.\n");
        return;
    }

    float totalDia = 0.0;

    for (int i = 0; i < totalVendas; i++) {
        printf("\nPedido %d:\n", i + 1);
        printf("Cliente: %s (CPF: %s)\n", vendas[i].cliente.nome, vendas[i].cliente.cpf);
        printf("Produto: %s (Cod: %d)\n", vendas[i].descricao, vendas[i].codigo);
        printf("Qtd: %d | Preco Unit.: R$ %.2f\n", vendas[i].quantidade, vendas[i].precoUnitario);
        if (vendas[i].taxaAplicada > 0) {
            printf("Taxa de Devolucao Aplicada: R$ %.2f\n", vendas[i].taxaAplicada);
        }
        printf("Valor Total do Item: R$ %.2f\n", vendas[i].valorTotalItem);
        printf("------------------------------------------------------\n");
        
        totalDia += vendas[i].valorTotalItem;
    }

    printf("\nVALOR TOTAL DAS VENDAS DIARIAS: R$ %.2f\n", totalDia);
}

// Simula os dados dos meses anteriores para podermos gerar os relatórios mensais e anuais
void simularDadosMensais(MesFaturamento meses[]) {
    char nomes[12][20] = {"Janeiro", "Fevereiro", "Marco", "Abril", "Maio", "Junho", 
                          "Julho", "Agosto", "Setembro", "Outubro", "Novembro", "Dezembro"};
    float valores[12] = {12000.50, 9500.00, 15400.75, 11200.00, 18900.20, 14300.00, 
                         16700.80, 13400.00, 19800.50, 10500.00, 25600.90, 32100.00};

    for(int i = 0; i < QTD_MESES; i++) {
        meses[i].numeroMes = i + 1;
        strcpy(meses[i].nomeMes, nomes[i]);
        meses[i].faturamento = valores[i];
    }
}

void relatorioMensal(MesFaturamento meses[]) {
    printf("\n======================================================\n");
    printf("                  RELATORIO MENSAL                    \n");
    printf("======================================================\n");
    
    float totalConsolidado = 0.0;
    
    for (int i = 0; i < QTD_MESES; i++) {
        printf("%-10s: R$ %.2f\n", meses[i].nomeMes, meses[i].faturamento);
        totalConsolidado += meses[i].faturamento;
    }
    
    printf("------------------------------------------------------\n");
    printf("VALOR TOTAL CONSOLIDADO DO ANO: R$ %.2f\n", totalConsolidado);
}

// ALGORITMO DE ORDENAÇÃO (Bubble Sort)
void ordenarFaturamentoDecrescente(MesFaturamento meses[], int tamanho) {
    MesFaturamento temp;
    for (int i = 0; i < tamanho - 1; i++) {
        for (int j = 0; j < tamanho - i - 1; j++) {
            if (meses[j].faturamento < meses[j+1].faturamento) {
                // Troca as posições
                temp = meses[j];
                meses[j] = meses[j+1];
                meses[j+1] = temp;
            }
        }
    }
}

void relatorioAnual(MesFaturamento meses[]) {
    // Cria uma cópia para não bagunçar a ordem original dos meses no array principal
    MesFaturamento copiaMeses[QTD_MESES];
    float totalAno = 0.0;

    for (int i = 0; i < QTD_MESES; i++) {
        copiaMeses[i] = meses[i];
        totalAno += meses[i].faturamento;
    }

    // Chama a função com o algoritmo de ordenação
    ordenarFaturamentoDecrescente(copiaMeses, QTD_MESES);

    printf("\n======================================================\n");
    printf("  RELATORIO ANUAL (ORDEM DECRESCENTE DE FATURAMENTO)  \n");
    printf("======================================================\n");
    
    for (int i = 0; i < QTD_MESES; i++) {
        printf("%d Lugar: %-10s | Faturamento: R$ %.2f\n", i + 1, copiaMeses[i].nomeMes, copiaMeses[i].faturamento);
    }
    
    printf("------------------------------------------------------\n");
    printf("TOTAL DE VENDAS REALIZADAS NO ANO: R$ %.2f\n", totalAno);
}