#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <dirent.h>
#include "funcoes.h"
#include "xlsxwriter.h"

int main(int argc, char *argv[])
{
    // Criando a planilha excel
    lxw_workbook  *workbook  = workbook_new("Laudo_Extraido.xlsx");
    lxw_worksheet *worksheet = workbook_add_worksheet(workbook, NULL);

    // Fazendo cabecalho da planilha
    worksheet_write_string(worksheet, 0, 0, "Endereco", NULL);
    worksheet_write_string(worksheet, 0, 1, "Coordenadas", NULL);
    worksheet_write_string(worksheet, 0, 2, "Valor Total", NULL);
    worksheet_write_string(worksheet, 0, 3, "Valor do Terreno", NULL);
    worksheet_write_string(worksheet, 0, 4, "Valor Area Construida", NULL);
    worksheet_write_string(worksheet, 0, 5, "Valor das Benfeitorias", NULL);
    worksheet_write_string(worksheet, 0, 6, "Area do Terreno", NULL);
    worksheet_write_string(worksheet, 0, 7, "Area Construida", NULL);
    worksheet_write_string(worksheet, 0, 8, "Criterio de Avaliacao", NULL);
    worksheet_write_string(worksheet, 0, 9, "Metodo de Avaliacao", NULL);
    worksheet_write_string(worksheet, 0, 10, "Data do Laudo", NULL);
    worksheet_write_string(worksheet, 0, 11, "Numero do Laudo", NULL);
    worksheet_write_string(worksheet, 0, 12, "Confrontante Frente", NULL);
    worksheet_write_string(worksheet, 0, 13, "Confrontante Fundo", NULL);
    worksheet_write_string(worksheet, 0, 14, "Confrontante Lateral Direita", NULL);
    worksheet_write_string(worksheet, 0, 15, "Confrontante Lateral Esquerda", NULL);
    worksheet_write_string(worksheet, 0, 16, "Ponto de Referencia", NULL);
    worksheet_write_string(worksheet, 0, 17, "Limitacao Administrativa", NULL);
    worksheet_write_string(worksheet, 0, 18, "Estado de Conservacao", NULL);

    // Loop para cada arquivo pdf
    for (int i = 1; i < argc; i++) {
        char *caminho_pdf = argv[i]; // recebe o caminho do pdf especifico
        int linha = i; 

        printf("Processando arquivo %d de %d: %s\n", i, argc - 1, caminho_pdf);

        
        conversor(caminho_pdf); // Faz a conversao do pdf especifico do loop para txt
        DadosLaudo laudo = rastreador(); // Filtra os dados do txt gerado
        
        // Escreve na planilha os dados encontrados do pdf especifico do loop numa linha, de acordo com o cabecalho, pulando uma linha a cada loop
        worksheet_write_string(worksheet, linha, 0, laudo.endereco, NULL);
        worksheet_write_string(worksheet, linha, 1, laudo.coordenadas, NULL);
        worksheet_write_string(worksheet, linha, 2, laudo.valor_total, NULL);
        worksheet_write_string(worksheet, linha, 3, laudo.valor_do_terreno, NULL);
        worksheet_write_string(worksheet, linha, 4, laudo.valor_area_construida, NULL);
        worksheet_write_string(worksheet, linha, 5, laudo.valor_benfeitorias, NULL);
        worksheet_write_string(worksheet, linha, 6, laudo.area_terreno, NULL);
        worksheet_write_string(worksheet, linha, 7, laudo.area_construida, NULL);
        worksheet_write_string(worksheet, linha, 8, laudo.criterio_avaliacao, NULL);
        worksheet_write_string(worksheet, linha, 9, laudo.metodo_avaliacao, NULL);
        worksheet_write_string(worksheet, linha, 10, laudo.data_laudo, NULL);
        worksheet_write_string(worksheet, linha, 11, laudo.numero_laudo, NULL);
        worksheet_write_string(worksheet, linha, 12, laudo.confrontante_frente, NULL);
        worksheet_write_string(worksheet, linha, 13, laudo.confrontante_fundo, NULL);
        worksheet_write_string(worksheet, linha, 14, laudo.confrontante_lateral_direita, NULL);
        worksheet_write_string(worksheet, linha, 15, laudo.confrontante_lateral_esquerda, NULL);
        worksheet_write_string(worksheet, linha, 16, laudo.ponto_de_referencia, NULL);
        worksheet_write_string(worksheet, linha, 17, laudo.limitacao_administrativa, NULL);
        worksheet_write_string(worksheet, linha, 18, laudo.estado_conservacao, NULL);
        
    }

    
    workbook_close(workbook);
    
    printf("Processo concluido com sucesso.\n");
    return 0;
}
