#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <dirent.h>
#include "funcoes.h"
#include "xlsxwriter.h"

void main(void)
{
    conversor();
    DadosLaudo laudo = rastreador();

    lxw_workbook  *workbook  = workbook_new("Laudo_Extraido.xlsx");
    lxw_worksheet *worksheet = workbook_add_worksheet(workbook, NULL);

    worksheet_write_string(worksheet, 0, 0, "Endereco", NULL);
    worksheet_write_string(worksheet, 1, 0, laudo.endereco, NULL);
    
    worksheet_write_string(worksheet, 0, 1, "Coordenadas", NULL);
    worksheet_write_string(worksheet, 1, 1, laudo.coordenadas, NULL);
    
    worksheet_write_string(worksheet, 0, 2, "Valor Total", NULL);
    worksheet_write_string(worksheet, 1, 2, laudo.valor_total, NULL);
    
    worksheet_write_string(worksheet, 0, 3, "Valor do Terreno", NULL);
    worksheet_write_string(worksheet, 1, 3, laudo.valor_do_terreno, NULL);
    
    worksheet_write_string(worksheet, 0, 4, "Valor das Benfeitorias", NULL);
    worksheet_write_string(worksheet, 1, 4, laudo.valor_benfeitorias, NULL);
    
    worksheet_write_string(worksheet, 0, 5, "Area do Terreno", NULL);
    worksheet_write_string(worksheet, 1, 5, laudo.area_terreno, NULL);
    
    worksheet_write_string(worksheet, 0, 6, "Area Construida", NULL);
    worksheet_write_string(worksheet, 1, 6, laudo.area_construida, NULL);
    
    worksheet_write_string(worksheet, 0, 7, "Estado de Conservacao", NULL);
    worksheet_write_string(worksheet, 1, 7, laudo.estado_conservacao, NULL);
    
    worksheet_write_string(worksheet, 0, 8, "Criterio de Avaliacao", NULL);
    worksheet_write_string(worksheet, 1, 8, laudo.criterio_avaliacao, NULL);
    
    worksheet_write_string(worksheet, 0, 9, "Metodo de Avaliacao", NULL);
    worksheet_write_string(worksheet, 1, 9, laudo.metodo_avaliacao, NULL);
    
    worksheet_write_string(worksheet, 0, 10, "Data do Laudo", NULL);
    worksheet_write_string(worksheet, 1, 10, laudo.data_laudo, NULL);
    
    worksheet_write_string(worksheet, 0, 11, "Numero do Laudo", NULL);
    worksheet_write_string(worksheet, 1, 11, laudo.numero_laudo, NULL);
    
    worksheet_write_string(worksheet, 0, 12, "Confrontante Frente", NULL);
    worksheet_write_string(worksheet, 1, 12, laudo.confrontante_frente, NULL);
    
    worksheet_write_string(worksheet, 0, 13, "Confrontante Fundo", NULL);
    worksheet_write_string(worksheet, 1, 13, laudo.confrontante_fundo, NULL);
   
    worksheet_write_string(worksheet, 0, 14, "Confrontante Lateral Direita", NULL);
    worksheet_write_string(worksheet, 1, 14, laudo.confrontante_lateral_direita, NULL);
    
    worksheet_write_string(worksheet, 0, 15, "Confrontante Lateral Esquerda", NULL);
    worksheet_write_string(worksheet, 1, 15, laudo.confrontante_lateral_esquerda, NULL);
    
    worksheet_write_string(worksheet, 0, 16, "Ponto de Referencia", NULL);
    worksheet_write_string(worksheet, 1, 16, laudo.ponto_de_referencia, NULL);
    
    worksheet_write_string(worksheet, 0, 17, "Limitacao Administrativa", NULL);
    worksheet_write_string(worksheet, 1, 17, laudo.limitacao_administrativa, NULL);
    
    worksheet_write_string(worksheet, 0, 18, "Valor Area Construida", NULL);
    worksheet_write_string(worksheet, 1, 18, laudo.valor_area_construida, NULL);
    
    workbook_close(workbook);
    
    return 0;
}