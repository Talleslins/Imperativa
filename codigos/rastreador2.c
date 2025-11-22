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





#include <stdio.h>
#include <string.h>
#include <ctype.h>

// 1. DEFINIÇÃO DA STRUCT (o que ele vai procurar)
typedef struct {
    char endereco[300];
    char coordenadas[100];
    char valor_total[100];
    char area_terreno[100];
    char area_construida[100];
    char estado_conservacao[100];
    // No futuro, você pode adicionar facilmente:
    // char proprietario[200];
    // char dado_que_quiser[200];
} DadosLaudo;

int main(void){

    FILE *arquivo;
    arquivo = fopen("temp_saida1.txt", "r");

    if (arquivo == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        return 1;
    }

    DadosLaudo laudo;

    // Inicializa a struct com strings vazias
    memset(&laudo, 0, sizeof(DadosLaudo));

    // Flags de contexto              // Variáveis para controlar o que estamos buscando
    int contexto_localizacao = 0;     int flag_localizacao_encontrada = 0;
    int contexto_coordenadas = 0;     int flag_coordenadas_encontradas = 0;
    int contexto_valor = 0;           int flag_valor_encontrado = 0;
    int contexto_area_terreno = 0;    int flag_area_terreno_encontrada = 0;
    int contexto_area_construida = 0; int flag_area_construida_encontrada = 0;
    int contexto_conservacao = 0;     int flag_conservacao_encontrada = 0;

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
            if (strstr(linha, "m") != NULL && (isdigit(linha[0]) || isdigit(linha[1]))) {// Verifica se tem "m" e se começa com número
                strcpy(laudo.area_terreno, linha_original);
                contexto_area_terreno = 0;
                flag_area_terreno_encontrada = 1;
            }
        }

        if (contexto_area_construida == 1 && flag_area_construida_encontrada == 0) {
            if (strstr(linha, "m") != NULL && (isdigit(linha[0]) || isdigit(linha[1]))){
                strcpy(laudo.area_construida, linha_original);
                contexto_area_construida = 0;
                flag_area_construida_encontrada = 1;
            }
        }

        if (contexto_conservacao == 1 && flag_conservacao_encontrada == 0) {
            if (strstr(linha, "bom") != NULL || strstr(linha, "regular") != NULL || strstr(linha, "ruim") != NULL) {
                strcpy(laudo.estado_conservacao, linha_original);
                contexto_conservacao = 0;
                flag_conservacao_encontrada = 1;
            }
        }
    }
    fclose(arquivo);

    // printando pra ver se tá pegando os dados certos
    
    printf("=== RELATÓRIO EXTRAÍDO ===\n");
    printf("ENDEREÇO..: %s\n", laudo.endereco);
    printf("COORDENADAS: %s\n", laudo.coordenadas);
    printf("VALOR.....: %s\n", laudo.valor_total);
    printf("ÁREA TERRENO..: %s\n", laudo.area_terreno);
    printf("ÁREA CONSTRUÍDA: %s\n", laudo.area_construida);
    printf("ESTADO DE CONSERVAÇÃO: %s\n", laudo.estado_conservacao);
    
    // Quando tiver pronto o programa vai salvar esses dados da struct em um arquivo txt
    // fprintf(novo_arquivo, "%s;%s;%s\n", laudo.endereco, laudo.coordenadas, laudo.valor_total);

    return 0;
}