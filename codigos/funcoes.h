#define funcoes_h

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

char* achararquivo();
char * achararquivotxt();
int conversor();
DadosLaudo rastreador();

