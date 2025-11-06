#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>


char* achararquivo()
{
    
    static char nome_arquivo[255];
    char *caminho = ".";
    DIR *d = opendir(caminho);
    struct dirent *entrada;
    while ((entrada = readdir(d))!=NULL){
        char *nome = entrada->d_name;
        size_t len = strlen(nome);    

        if(len>4 && strcmp(nome+len-4,".pdf")==0)
        {
            strcpy(nome_arquivo,nome);
            break;
        }
        
    }
    closedir(d);
    return nome_arquivo;
    
    
    
}
#define NOME_TXT_TEMPORARIO "temp_saida1.txt"

int main() {
    char nomearquivo[256]; 
    strcpy(nomearquivo, achararquivo());
    char *pdf_entrada = nomearquivo; // PDF que queremos ler
    char comando[2000];

    // --- PARTE 1: Converter usando system() ---
   
    snprintf(comando, sizeof(comando), "pdftotext \"%s\" \"%s\"", pdf_entrada, NOME_TXT_TEMPORARIO);
   
    int status = system(comando);
    if (status != 0) {
        fprintf(stderr, "Erro ao converter o PDF.\n");
        return 1;
    }
    printf("PDF convertido para %s com sucesso.\n", NOME_TXT_TEMPORARIO);

    // --- PARTE 2: Ler o .txt que acabamos de criar ---
   
    FILE *arquivo_txt = fopen(NOME_TXT_TEMPORARIO, "r");
    if (arquivo_txt == NULL) {
        fprintf(stderr, "Erro ao abrir o arquivo %s.\n", NOME_TXT_TEMPORARIO);
        return 1;
    }

    printf("--- Conteúdo do arquivo de texto ---\n");
    char linha[1000000];
    while (fgets(linha, sizeof(linha), arquivo_txt) != NULL) {
        // Agora o texto está na variável 'linha'
        printf("%s", linha);
    }
    printf("--- Fim do conteúdo ---\n");

    // --- PARTE 3: Limpeza ---
    fclose(arquivo_txt);
   
    // remove(NOME_TXT_TEMPORARIO); // Descomente esta linha se quiser apagar o .txt no final
   
    return 0;
}
