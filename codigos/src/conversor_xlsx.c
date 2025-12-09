/* Um breve resumo. Vamos supor que você fosse manualmente pegar as informações.
Primeiro você definiria o que quer pegar (endereço, coordenadas, valor final, área...)
Depois, você procuraria essas palavras-chave no txt
Por último você veria as informações que acompanham essas palavras-chave procurando aquela que condiz

Por ex se no txt tiver assim:

Localização: 
Coordenadas:

Rua das Flores, 123, Bairro Jardim, Cidade XYZ
12°34'56"S 45°67'89"O

Fica claro oq é endereço e oq são coordenadas. Então o programa faz isso automaticamente.
Assim que ele encontra uma palavra-chave, ele ativa um "contexto" que diz "agora vem o endereço" ou "agora vem as coordenadas". E aí ele procura a linha que condiz com o que ele tá procurando.
*/

/* Falta implementar:

Valor do terreno
Valor da área construída
Valor da construção nova (acho que é o mesmo que valor de benfeitorias)

Mecanismo que pule o sumário/índice (se houver)
*/

#include <dirent.h> 
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include "xlsxwriter.h"
// 1. DEFINIÇÃO DA STRUCT (o que ele vai procurar)
typedef struct {
    char endereco[300];
    char coordenadas[100];
    char valor_total[100];
    char valor_do_terreno[100];
    char valor_da_edificacao[100];
    char valor_benfeitorias[100];
    char area_terreno[100];
    char area_construida[100];
    char estado_conservacao[100];
    char criterio_avaliacao[200];
    char metodo_avaliacao[200];
    char data_laudo[50];
    char numero_laudo[50];
    char confrontante_frente[200];
    char confrontante_fundo[200];
    char confrontante_lateral_direita[200];
    char confrontante_lateral_esquerda[200];
    char ponto_de_referencia[200];
    char limitacao_administrativa[200];
    char valor_area_construida[100];
    // No futuro, você pode adicionar facilmente:
    // char proprietario[200];
    // char dado_que_quiser[200];
} DadosLaudo;

int strstr2(char *linha, char *termo_busca);
void remove_char(char *str, char alvo);
float valor11 = 0.0;

char* achararquivotxt()
{ 
    
    static char nome_arquivo_txt[255];
    char *caminho = ".";//o "." significa para procurar na path atual
    DIR *d = opendir(caminho);//abrindo a pasta 
    struct dirent *entrada;
    // o laço abaixo procura o arquivo na pasta pelo tamanho minimo e pelo final .txt
    while ((entrada = readdir(d))!=NULL){
        char *nome_txt = entrada->d_name;
        size_t len = strlen(nome_txt);  // extraindo tamanho 

        if(len>4 && strcmp(nome_txt+len-4,".txt")==0)// condição de escolha 
        {
            strcpy(nome_arquivo_txt,nome_txt);//copia a string escolhida na variavel 
            break;
        }
        
    }
    closedir(d);//fecha a pasta
    
    return nome_arquivo_txt;
}

int main(void){

    FILE *arquivo;
    
    char *txt = achararquivotxt();
    arquivo = fopen(txt, "r");

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return 1;
    }

    DadosLaudo laudo;

    // Inicializa a struct com 0
    memset(&laudo, 0, sizeof(DadosLaudo));

    // Flags de contexto                                // Flags só pra dizer que encontrou e ñ precisa procurar mais
    int contexto_localizacao = 0;                       int flag_localizacao_encontrada = 0;
    int contexto_coordenadas = 0;                       int flag_coordenadas_encontradas = 0;
    int contexto_valor = 0;                             int flag_valor_encontrado = 0;
    int contexto_valor_do_terreno = 0;                  int flag_valor_do_terreno_encontrado = 0;
    int contexto_valor_da_edificacao = 0;               int flag_valor_da_edificacao_encontrado = 0;
    int contexto_valor_da_benfeitoria = 0;              int flag_valor_da_benfeitoria_encontrado = 0;
    int contexto_area_terreno = 0;                      int flag_area_terreno_encontrada = 0;
    int contexto_area_construida = 0;                   int flag_area_construida_encontrada = 0;
    int contexto_conservacao = 0;                       int flag_conservacao_encontrada = 0;
    int contexto_criterio_avaliacao = 0;                int flag_criterio_avaliacao_encontrado = 0;
    int contexto_metodo_avaliacao = 0;                  int flag_metodo_avaliacao_encontrado = 0;
    int contexto_data_laudo = 0;                        int flag_data_laudo_encontrada = 0;
    int contexto_numero_laudo = 0;                      int flag_numero_laudo_encontrado = 0;
    int contexto_confrontantes = 0;                     int flag_confrontantes_encontrados = 0;
    int contexto_confrontante_frente = 0;               int flag_confrontante_frente_encontrado = 0;
    int contexto_confrontante_fundo = 0;                int flag_confrontante_fundo_encontrado = 0;
    int contexto_confrontante_lateral_direita = 0;      int flag_confrontante_lateral_direita_encontrado = 0;
    int contexto_confrontante_lateral_esquerda = 0;     int flag_confrontante_lateral_esquerda_encontrado = 0;
    int contexto_ponto_de_referencia = 0;               int flag_ponto_de_referencia_encontrado = 0;
    int contexto_limitacao_administrativa = 0;          int flag_limitacao_administrativa_encontrada = 0;
    int contexto_valor_area_construida = 0;             int flag_valor_area_construida_encontrado = 0;

    int ignorar_leitura = 0; // 0 = LENDO, 1 = IGNORANDO (usado pra pular sumário)

    char linha[1000];
    char linha_original[1000]; // Vamos guardar a original pq o C não suporta bem acentos

    while ( fgets(linha, sizeof(linha), arquivo) ) { 

        // Limpa o \n (enter) do final da linha para ficar limpo na struct
        linha[strcspn(linha, "\n")] = 0;

        strcpy(linha_original, linha);

        // Passando letras pra minúsculas para facilitar a busca
        int length = strlen(linha);
        for (int i = 0; i < length; i++) {
            linha[i] = tolower(linha[i]);
        }

        if (ignorar_leitura == 0) {
            // Se encontrar "sumário" ou "índice", ATIVA o modo ignorar
            if (strstr2(linha, "sum#rio") || strstr(linha, "indice") || strstr2(linha, "#ndice")) {
                ignorar_leitura = 1;
                continue; // Pula para a próxima linha imediatamente
            }
        }

        // 2. Se estamos ignorando (dentro do sumário ou indice), verificamos se acabou
        if (ignorar_leitura == 1) {
            // Se encontrar "página" ou "conclusão", DESATIVA o modo ignorar e volta a ler
            if (strstr2(linha, "p#gina") || strstr2(linha, "conclus#o")) {
                ignorar_leitura = 0;
            } else {
                // Se não achou a palavra para voltar, continua ignorando e pula a linha
                continue; 
            }
        }

        // Procurando os gatilhos de contexto

        // 1. Gatilho de Localização
        if (strstr(linha, "localiza") != NULL || strstr(linha, "endere") != NULL) {
            contexto_localizacao = 1; // Se ele achar a string "localiza" ou "endere" na linha, vai retornar diferente de NULL
                                     // e aí a gente liga o contexto de localização, pq o endereço está próximo. Sendo assim, a próxima linha com "rua", "av." ou "avenida" que ele achar será o endereço. (linha 90)
        }                             // Além disso as palavras tão "comidas" pq não podem ter acento ou ç


        // 2. Gatilho de Coordenadas, e assim por diante...
        if (strstr(linha, "coordenadas") != NULL)  {
            contexto_coordenadas = 1;
        }
        
        if (strstr(linha, "resultado da") != NULL) {
            contexto_valor = 1;
        }

        if (strstr(linha, "rea do terreno") != NULL) {
            contexto_area_terreno = 1;
        }

        if (strstr(linha, "rea constru") != NULL) {
            contexto_area_construida = 1;
        }

        if (strstr(linha, "estado de conserva") != NULL) {
            contexto_conservacao = 1;
        }

        if (strstr2(linha, "crit#rio")) {
            contexto_criterio_avaliacao = 1;
        }

        if (strstr2(linha, "m#todo") || strstr(linha, "metodologia")) {
            contexto_metodo_avaliacao = 1;
        }

        if (strstr(linha, "data do laudo") != NULL || strstr(linha, "data da avalia") != NULL || strstr(linha, "data da vistoria") != NULL || strstr(linha, "data da realiza") != NULL) {
            contexto_data_laudo = 1;
        }

        if (strstr(linha, "mero do laudo") != NULL || strstr(linha, "nº") != NULL) {
            contexto_numero_laudo = 1;
        }

        if (strstr(linha, "confrontantes") != NULL) {
            contexto_confrontantes = 1;
        }

        if (contexto_confrontantes == 1) {
            if (strstr(linha, "frente") != NULL) {
                contexto_confrontante_frente = 1;
            }
            if (strstr(linha, "fundo") != NULL) {
                contexto_confrontante_fundo = 1;
            }
            if (strstr(linha, "lateral direita") != NULL || strstr(linha, "lado direito") != NULL || strstr(linha, "l/d") != NULL) {
                contexto_confrontante_lateral_direita = 1;
            }
            if (strstr(linha, "lateral esquerda") != NULL || strstr(linha, "lado esquerdo") != NULL || strstr(linha, "l/e") != NULL) {
                contexto_confrontante_lateral_esquerda = 1;
            }
        }

        if (strstr(linha, "ponto de refer") != NULL) {
            contexto_ponto_de_referencia = 1;
        }
        
        if (strstr(linha, "valor do terreno") != NULL) {
            contexto_valor_do_terreno = 1;
        }

        if (strstr(linha, "limita") != NULL || strstr(linha, "restri") != NULL) {
            contexto_limitacao_administrativa = 1;
        }

        if (strstr(linha, "valor total das benfeitorias") != NULL) {
            contexto_valor_da_benfeitoria = 1;
        }

        if (strstr2(linha, "edifica#es")) {
           
            contexto_valor_area_construida = 1;
        }

        // Agora, dentro de cada contexto, vamos buscar as informações específicas

        if (contexto_localizacao == 1 && flag_localizacao_encontrada == 0) { // Essa flag é pra não sobrescrever se já achou
            if (strstr(linha, "rua") != NULL || strstr(linha, "av.") != NULL || strstr(linha, "avenida") != NULL) {
                strcpy(laudo.endereco, linha_original);
                contexto_localizacao = 0; 
                flag_localizacao_encontrada = 1;
                
            }
        }

        if (contexto_coordenadas == 1 && flag_coordenadas_encontradas == 0) {
            if (strstr(linha, "°" ) != NULL) {
                strcpy(laudo.coordenadas, linha_original);
                contexto_coordenadas = 0;
                flag_coordenadas_encontradas = 1;
            }
        }
        
        if (contexto_valor == 1 && flag_valor_encontrado == 0) {
            if (strstr(linha, "r$") != NULL) {
                strcpy(laudo.valor_total, linha_original);
                contexto_valor = 0;
                flag_valor_encontrado = 1;
            }
        }

        if (contexto_area_terreno == 1 && flag_area_terreno_encontrada == 0) {
            if (strstr2(linha, "m#") ) {// Verifica se tem "m" e se começa com número
                strcpy(laudo.area_terreno, linha_original);
                char linha_temp[100];
                strcpy(linha_temp, linha);
                remove_char(linha_temp, '.');
                remove_char(linha_temp, ',');

                valor11 = atof(linha_temp);
                valor11 = valor11 / 100; // Porque tirou a vírgula

                contexto_area_terreno = 0;
                flag_area_terreno_encontrada = 1;
            }
        }

        if (contexto_area_construida == 1 && flag_area_construida_encontrada == 0) {
            if (strstr2(linha, "m#") ){

                char linha_temp[100];
                strcpy(linha_temp, linha);
                remove_char(linha_temp, '.');
                remove_char(linha_temp, ',');

                float valor = atof(linha_temp);
                valor = valor / 100; // Porque tirou a vírgula

                if (valor != valor11) { // A área construída não pode ser igual que a área do terreno
                strcpy(laudo.area_construida, linha_original);
                contexto_area_construida = 0;
                flag_area_construida_encontrada = 1;
                }
            }
        }

        if (contexto_conservacao == 1 && flag_conservacao_encontrada == 0) {
            if (strstr(linha, "bom") != NULL || strstr(linha, "regular") != NULL || strstr(linha, "ruim") != NULL) {
                strcpy(laudo.estado_conservacao, linha_original);
                contexto_conservacao = 0;
                flag_conservacao_encontrada = 1;
            }
        }

        if (contexto_criterio_avaliacao == 1 && flag_criterio_avaliacao_encontrado == 0) {
            if (strstr(linha, "heidecke") != NULL) {
                strcpy(laudo.criterio_avaliacao, linha_original);
                contexto_criterio_avaliacao = 0;
                flag_criterio_avaliacao_encontrado = 1;
            }
        }

        if (contexto_metodo_avaliacao == 1 && flag_metodo_avaliacao_encontrado == 0) {
            if (strstr(linha, "comparativo") != NULL || strstr(linha, "evolutivo") != NULL) {
                strcpy(laudo.metodo_avaliacao, linha_original);
                contexto_metodo_avaliacao = 0;
                flag_metodo_avaliacao_encontrado = 1;
            }
        }

        if (contexto_data_laudo == 1 && flag_data_laudo_encontrada == 0) {
            if (strstr(linha, "/") != NULL && !(strstr(linha, "-") != NULL)) {
                strcpy(laudo.data_laudo, linha_original);
                contexto_data_laudo = 0;
                flag_data_laudo_encontrada = 1;
            }
        }

        if (contexto_numero_laudo == 1 && flag_numero_laudo_encontrado == 0) {
            if (strstr(linha, "/") != NULL && strstr(linha, "-") != NULL) {
                strcpy(laudo.numero_laudo, linha_original);
                contexto_numero_laudo = 0;
                flag_numero_laudo_encontrado = 1;
            }
        }

        if (contexto_confrontante_frente == 1 && flag_confrontante_frente_encontrado == 0) {
            if (strstr(linha, "av.") != NULL || strstr(linha, "avenida") != NULL || strstr(linha, "rua") != NULL || strstr(linha, "travessa") != NULL || strstr(linha, "sec.") || strstr(linha, "rodovia") != NULL || strstr2(linha, "im#ve") || strstr(linha, "arrimo") != NULL) {
                strcpy(laudo.confrontante_frente, linha_original);
                contexto_confrontante_frente = 0;
                flag_confrontante_frente_encontrado = 1;
                continue;
            }
            
        }

        if (contexto_confrontante_fundo == 1 && flag_confrontante_fundo_encontrado == 0) {
            if (strstr(linha, "av.") != NULL || strstr(linha, "avenida") != NULL || strstr(linha, "rua") != NULL || strstr(linha, "travessa") != NULL || strstr(linha, "sec.") || strstr(linha, "rodovia") != NULL || strstr2(linha, "im#ve")|| strstr(linha, "arrimo") != NULL) {
                strcpy(laudo.confrontante_fundo, linha_original);
                contexto_confrontante_fundo = 0;
                flag_confrontante_fundo_encontrado = 1;
                continue;
            }
        }

        if (contexto_confrontante_lateral_esquerda == 1 && flag_confrontante_lateral_esquerda_encontrado == 0) {
            if (strstr(linha, "av.") != NULL || strstr(linha, "avenida") != NULL || strstr(linha, "rua") != NULL || strstr(linha, "travessa") != NULL || strstr(linha, "sec.") != NULL || strstr(linha, "rodovia") != NULL || strstr2(linha, "im#ve") || strstr(linha, "arrimo") != NULL) {
                strcpy(laudo.confrontante_lateral_esquerda, linha_original);
                contexto_confrontante_lateral_esquerda = 0;
                flag_confrontante_lateral_esquerda_encontrado = 1;
                continue;
            }
        }

        if (contexto_confrontante_lateral_direita == 1 && flag_confrontante_lateral_direita_encontrado == 0) {
            if (strstr(linha, "av.") != NULL || strstr(linha, "avenida") != NULL || strstr(linha, "rua") != NULL || strstr(linha, "travessa") != NULL || strstr(linha, "sec.") != NULL || strstr(linha, "rodovia") != NULL || strstr2(linha, "im#ve") || strstr(linha, "arrimo") != NULL) {
                strcpy(laudo.confrontante_lateral_direita, linha_original);
                contexto_confrontante_lateral_direita = 0;
                flag_confrontante_lateral_direita_encontrado = 1;
                continue;
            }
        }

        if (contexto_ponto_de_referencia == 1 && flag_ponto_de_referencia_encontrado == 0) {
             if (strstr(linha, "av.") != NULL || strstr(linha, "avenida") != NULL || strstr(linha, "rua") != NULL || strstr(linha, "travessa") != NULL || strstr(linha, "sec.") != NULL || strstr(linha, "rodovia") != NULL || strstr2(linha, "im#ve") || strstr(linha, "arrimo") != NULL) {
                strcpy(laudo.ponto_de_referencia, linha_original);
                contexto_ponto_de_referencia = 0;
                flag_ponto_de_referencia_encontrado = 1;
            }
        }

        if (contexto_limitacao_administrativa == 1 && flag_limitacao_administrativa_encontrada == 0) {
            if (strstr(linha, "lei") != NULL || strstr(linha, "decreto") != NULL || strstr(linha, "portaria") != NULL) {
                strcpy(laudo.limitacao_administrativa, linha_original);
                contexto_limitacao_administrativa = 0;
                flag_limitacao_administrativa_encontrada = 1;
            }
        }

        if (contexto_valor_do_terreno == 1 && flag_valor_do_terreno_encontrado == 0) {
            if (((isdigit(linha[0]) && isdigit(linha[1])) || (isdigit(linha[3]) && isdigit(linha[4])) ) && (strstr(linha, ".") != NULL || strstr(linha, ",") != NULL)
         ) {
                char linha_temp[100];
                strcpy(linha_temp, linha);
                remove_char(linha_temp, '.');
                remove_char(linha_temp, ',');

                float valor = atof(linha_temp);
                valor = valor / 100; // Porque tirou a vírgula


                if (valor >= 80000) { // Pra garantir que não é um número qualquer
                    strcpy(laudo.valor_do_terreno, linha_original);
                    contexto_valor_do_terreno = 0;
                    flag_valor_do_terreno_encontrado = 1;
                }
            }
        }
            if (contexto_valor_da_benfeitoria == 1 && flag_valor_da_benfeitoria_encontrado == 0) {
            if (( (isdigit(linha[0]) ) || (isdigit(linha[3])) ) && (strstr(linha, ".") != NULL || strstr(linha, ",") != NULL)
         ) {
                char linha_temp[100];
                strcpy(linha_temp, linha);
                remove_char(linha_temp, '.');
                remove_char(linha_temp, ',');

                float valor = atof(linha_temp);
                valor = valor / 100; // Porque tirou a vírgula
                if (valor >= 5000 && valor <= 100000) { // Pra garantir que não é um número qualquer
                    strcpy(laudo.valor_benfeitorias, linha_original);
                    contexto_valor_da_benfeitoria = 0;
                    flag_valor_da_benfeitoria_encontrado = 1;
                }
    
            }

        }

        if (contexto_valor_area_construida == 1 && flag_valor_area_construida_encontrado == 0){
            if (((isdigit(linha[0]) && isdigit(linha[1])) ||(isdigit(linha[3]) && isdigit(linha[4]))) && ((strstr(linha, ".") != NULL) || (strstr(linha, ",") != NULL)
         )) {
                char linha_temp[100];
                strcpy(linha_temp, linha);
                remove_char(linha_temp, '.');
                remove_char(linha_temp, ',');

                float valor = atof(linha_temp);
                valor = valor / 100; // Porque tirou a vírgula


                if (valor >= 100000) { // Pra garantir que não é um número qualquer
                    strcpy(laudo.valor_area_construida, linha_original);
                    contexto_valor_area_construida = 0;
                    flag_area_construida_encontrada = 1;
                }
            }
        }
    }
    fclose(arquivo);

    // escrevendo para um arquivo excel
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


// substitui a função strstr para permitir buscas compostas com #, quando usar essa função não colocar o comparador != NULL
int strstr2(char *linha, char *termo_busca) {
    char *separador = strchr(termo_busca, '#');

    if (separador == NULL) {
        
        return (strstr(linha, termo_busca) != NULL);
    } 
    else {
        
        int tam_parte1 = separador - termo_busca;
        
        char parte1[50];
        char parte2[50];

        
        strncpy(parte1, termo_busca, tam_parte1);
        parte1[tam_parte1] = '\0';

        
        strcpy(parte2, separador + 1);

        
        char *ptr_inicio = strstr(linha, parte1);

        if (ptr_inicio == NULL) {
            return 0; 
        }

        
        if (strstr(ptr_inicio + tam_parte1, parte2) != NULL) {
            return 1; 
        }
    }
    return 0;
}



// Função que remove TODAS as ocorrências de um caractere
void remove_char(char *str, char alvo) {
    int escrita = 0;
    int leitura = 0;

    
    while (str[leitura] != '\0') {
        
        if (str[leitura] != alvo) {
           
            str[escrita] = str[leitura];
            escrita++;
        }
        
        leitura++;
    }
    
    
    str[escrita] = '\0';
}