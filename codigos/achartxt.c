#include <stdio.h>
#include <dirent.h> //biblioteca com as funções de analise de pastas 
#include <string.h>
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
