#include <stdio.h>
#include <dirent.h> //biblioteca com as funções de analise de pastas 
#include <string.h>//

char* achararquivo()
{
    
    static char nome_arquivo[255];
    char *caminho = ".";//o "." significa para procurar na path atual
    DIR *d = opendir(caminho);//abrindo a pasta 
    struct dirent *entrada;
    // o laço abaixo procura o arquivo na pasta pelo tamanho minimo e pelo final .pdf
    while ((entrada = readdir(d))!=NULL){
        char *nome = entrada->d_name;
        size_t len = strlen(nome);  // extraindo tamanho 

        if(len>4 && strcmp(nome+len-4,".pdf")==0)// condição de escolha 
        {
            strcpy(nome_arquivo,nome);//copia a string escolhida na variavel 
            break;
        }
        
    }
    closedir(d);//fecha a pasta 
    return nome_arquivo;
    
}