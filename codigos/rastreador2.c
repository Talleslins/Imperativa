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


Limitação administrativa


Valor do terreno
Valor da área construída
Valor da construção nova (acho que é o mesmo que valor de benfeitorias)

Mecanismo que pule o sumário/índice (se houver)
*/




#include <stdio.h>
#include <string.h>
#include <ctype.h>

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
    // No futuro, você pode adicionar facilmente:
    // char proprietario[200];
    // char dado_que_quiser[200];
} DadosLaudo;

int strstr2(char *linha, char *termo_busca);

int main(void){

    FILE *arquivo;
    arquivo = fopen("temp_saida1.txt", "r");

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
    int contexto_valor_terreno = 0;                     int flag_valor_terreno_encontrado = 0;          int counter_valor_terreno = 0; // Pra pular o primeiro "Cálculo do valor do terreno"
    int contexto_valor_edificacao = 0;                  int flag_valor_construcao_edificacao = 0;       int counter_valor_edificacao = 0; // Pra pular o primeiro "Cálculo do valor da edificação"
    int contexto_valor_benfeitorias = 0;                int flag_valor_benfeitorias_encontrado = 0;     int counter_valor_benfeitorias = 0; 
    int contexto_area_terreno = 0;                      int flag_area_terreno_encontrada = 0;
    int contexto_area_construida = 0;                   int flag_area_construida_encontrada = 0;
    int contexto_conservacao = 0;                       int flag_conservacao_encontrada = 0;
    int contexto_criterio_avaliacao = 0;                int flag_criterio_avaliacao_encontrado = 0;
    int contexto_metodo_avaliacao = 0;                  int flag_metodo_avaliacao_encontrado = 0;
    int contexto_data_laudo = 0;                        int flag_data_laudo_encontrada = 0;
    int contexto_numero_laudo = 0;                      int flag_numero_laudo_encontrado = 0;
    int contexto_confrontantes = 0;                     int flag_confrontantes_encontrados = 0;
    int contexto_confrontante_frente = 0;              int flag_confrontante_frente_encontrado = 0;
    int contexto_confrontante_fundo = 0;               int flag_confrontante_fundo_encontrado = 0;
    int contexto_confrontante_lateral_direita = 0;     int flag_confrontante_lateral_direita_encontrado = 0;
    int contexto_confrontante_lateral_esquerda = 0;    int flag_confrontante_lateral_esquerda_encontrado = 0;
    int contexto_ponto_de_referencia = 0;               int flag_ponto_de_referencia_encontrado = 0;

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

        if (strstr(linha, "lculo do valor do terreno") != NULL || strstr(linha, "lculo valor do terreno") != NULL) {
            counter_valor_terreno++;
            if (counter_valor_terreno > 1) {
                contexto_valor_terreno = 1;
            }
        }

        if (strstr(linha, "lculo do valor da edifica") != NULL || strstr(linha, "lculo valor da edifica") != NULL) {
            counter_valor_edificacao++;
            if (counter_valor_edificacao > 1) {
                contexto_valor_edificacao = 1;
            }
        }

        if (strstr(linha, "lculo do valor das benfeitorias") != NULL || strstr(linha, "lculo valor das benfeitorias") != NULL || strstr(linha, "lculo do valor da benfeitoria") != NULL || strstr(linha, "lculo valor da benfeitoria") != NULL || strstr(linha, "lculo das benfeitorias") != NULL || strstr(linha, "lculo da benfeitoria") != NULL) {
            counter_valor_benfeitorias++;
            if (counter_valor_benfeitorias > 1) {
                contexto_valor_benfeitorias = 1;
            }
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

        if (strstr(linha, "data do laudo") != NULL || strstr(linha, "data da avalia") != NULL || strstr(linha, "data da vistoria") != NULL) {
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

        if (contexto_valor_terreno == 1 && flag_valor_terreno_encontrado == 0) {
            if (strstr(linha, "r$") != NULL) {
                strcpy(laudo.valor_do_terreno, linha_original);
                contexto_valor_terreno = 0;
                flag_valor_terreno_encontrado = 1;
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

    }
    fclose(arquivo);

    // printando pra ver se tá pegando os dados certos

    printf("=== DADOS EXTRAÍDOS DO LAUDO ===\n");
    printf("ENDEREÇO..: %s\n", laudo.endereco);
    printf("COORDENADAS: %s\n", laudo.coordenadas);
    printf("VALOR.....: %s\n", laudo.valor_total);
    printf("ÁREA TERRENO..: %s\n", laudo.area_terreno);
    printf("ÁREA CONSTRUÍDA: %s\n", laudo.area_construida);
    printf("ESTADO DE CONSERVAÇÃO: %s\n", laudo.estado_conservacao);
    printf("CRITÉRIO DE AVALIAÇÃO: %s\n", laudo.criterio_avaliacao);
    printf("MÉTODO DE AVALIAÇÃO: %s\n", laudo.metodo_avaliacao);
    printf("DATA DO LAUDO: %s\n", laudo.data_laudo);
    printf("NÚMERO DO LAUDO: %s\n", laudo.numero_laudo);
    printf("CONFRONTANTE FRENTE: %s\n", laudo.confrontante_frente);
    printf("CONFRONTANTE LATERAL ESQUERDA: %s\n", laudo.confrontante_lateral_esquerda);
    printf("CONFRONTANTE LATERAL DIREITA: %s\n", laudo.confrontante_lateral_direita);
    printf("CONFRONTANTE FUNDO: %s\n", laudo.confrontante_fundo);
    printf("PONTO DE REFERÊNCIA: %s\n", laudo.ponto_de_referencia);
    
    // Quando tiver pronto o programa vai salvar esses dados da struct em um arquivo txt
    // fprintf(novo_arquivo, "%s;%s;%s\n", laudo.endereco, laudo.coordenadas, laudo.valor_total);

    return 0;
}


// substitui a função strstr para permitir buscas compostas com #, quando usar essa função não colocar o comparador != NULL
int strstr2(char *linha, char *termo_busca) {
    char *separador = strchr(termo_busca, '#');

    if (separador == NULL) {
        // Busca normal
        return (strstr(linha, termo_busca) != NULL);
    } 
    else {
        // --- MODO COMPOSTO ---
        int tam_parte1 = separador - termo_busca;
        
        char parte1[50];
        char parte2[50];

        // Copia e fecha a string parte 1
        strncpy(parte1, termo_busca, tam_parte1);
        parte1[tam_parte1] = '\0';

        // Copia a parte 2 (pula o #)
        strcpy(parte2, separador + 1);

        // 1. Acha a primeira parte
        char *ptr_inicio = strstr(linha, parte1);

        if (ptr_inicio == NULL) {
            return 0; 
        }

        // 2. Acha a segunda parte
        // O PULO DO GATO: ptr_inicio + tam_parte1
        // Isso faz o ponteiro pular a palavra "crit" e começar a buscar
        // EXATAMENTE no lixo, garantindo que não pegue nada repetido pra trás.
        if (strstr(ptr_inicio + tam_parte1, parte2) != NULL) {
            return 1; 
        }
    }
    return 0;
}