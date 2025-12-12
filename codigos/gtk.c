#include <direct.h>
#include <gtk/gtk.h>
#include <gio/gio.h>
#include <stdio.h>
#include <windows.h>

typedef struct {
    GtkWidget *window;
    GtkWidget *lbl_status;
    GtkWidget *spinner;
    GtkWidget *btn_open;
    char *planilha_path; 
    char *arquivo_temp_path;
    char *caminho_base;
} AppWidgets;

static char *obter_caminho_completo_meu_app() {
    wchar_t buffer[MAX_PATH];
    char *caminho_utf8 = NULL;
    char *caminho_final = NULL;

    
    if (GetModuleFileNameW(NULL, buffer, MAX_PATH) > 0) {
        
       
        caminho_utf8 = g_utf16_to_utf8(buffer, -1, NULL, NULL, NULL);
        
        if (caminho_utf8) {
            char *dir = g_path_get_dirname(caminho_utf8);
            
           
            caminho_final = g_build_filename(dir, "meu_app.exe", NULL);
            
            g_free(dir);
            g_free(caminho_utf8);
        }
    }

    return caminho_final;
}
static void on_open_clicked(GtkButton *button, gpointer user_data) {
    AppWidgets *widgets = (AppWidgets *)user_data;
    
    if (widgets->planilha_path) {
        GFile *file = g_file_new_for_path(widgets->planilha_path);
        GtkFileLauncher *launcher = gtk_file_launcher_new(file);
        
        
        gtk_file_launcher_launch(launcher, GTK_WINDOW(widgets->window), NULL, NULL, NULL);
        
        g_object_unref(launcher);
        g_object_unref(file);
    }
}

static void on_process_finished(GObject *source_object, GAsyncResult *result, gpointer user_data) {
    GSubprocess *subprocess = G_SUBPROCESS(source_object);
    AppWidgets *widgets = (AppWidgets *)user_data;
    GError *error = NULL;

    if (g_subprocess_wait_finish(subprocess, result, &error)) {
        
        if (g_subprocess_get_successful(subprocess)) {
            gtk_label_set_text(GTK_LABEL(widgets->lbl_status), "Sucesso! Planilha gerada.");
            gtk_widget_set_visible(widgets->btn_open, TRUE); 
        } else {
            gtk_label_set_text(GTK_LABEL(widgets->lbl_status), "Erro: O executável falhou.");
        }
    } else {
        g_print("Erro no subprocesso: %s\n", error->message);
        gtk_label_set_text(GTK_LABEL(widgets->lbl_status), "Erro crítico ao rodar.");
        g_clear_error(&error);
    }

    if (widgets->arquivo_temp_path) {
        g_print("Tentando apagar arquivo temporário: %s\n", widgets->arquivo_temp_path);
        
        if (remove(widgets->arquivo_temp_path) == 0) {
            g_print("Arquivo temporário removido com sucesso.\n");
        } else {
            g_print("Falha ao remover arquivo temporário.\n");
        }

        
        g_free(widgets->arquivo_temp_path);
        widgets->arquivo_temp_path = NULL;
    }
   

    gtk_spinner_stop(GTK_SPINNER(widgets->spinner));
}
   
 


static void run_external_tool(const char *input_path, AppWidgets *widgets) {
    
    char *output = g_strdup_printf("Laudo_Extraido.xlsx");
    
    // Limpa caminhos antigos da memória, se houver
    if (widgets->planilha_path) g_free(widgets->planilha_path);
    widgets->planilha_path = output; 

    if (widgets->arquivo_temp_path) g_free(widgets->arquivo_temp_path); 
    widgets->arquivo_temp_path = g_strdup(input_path);
    
    // Obtém o caminho do executável
    char *caminho_executavel = obter_caminho_completo_meu_app();
    
    // -------------------------------------------------------------
    // BLOCO DE DIAGNÓSTICO: Verifica se o arquivo existe fisicamente
    // -------------------------------------------------------------
    if (caminho_executavel == NULL || !g_file_test(caminho_executavel, G_FILE_TEST_EXISTS)) {
        char *msg_erro = g_strdup_printf("ARQUIVO SUMIU:\nO Windows diz que o arquivo não existe aqui:\n%s", 
                                         caminho_executavel ? caminho_executavel : "Caminho Nulo");
        
        // Mostra na tela do usuário
        gtk_label_set_text(GTK_LABEL(widgets->lbl_status), msg_erro);
        g_print("%s\n", msg_erro); // Log
        
        if (caminho_executavel) g_free(caminho_executavel);
        if (msg_erro) g_free(msg_erro);
        return; // PARA AQUI se não achar o arquivo
    }
    // -------------------------------------------------------------

    g_print("Arquivo validado no disco! Tentando executar: %s\n", caminho_executavel); 

    const char *argv[] = { caminho_executavel, input_path, output, NULL };
   
    GError *error = NULL;
    
    // Tenta executar
    GSubprocess *subprocess = g_subprocess_newv(argv, G_SUBPROCESS_FLAGS_NONE, &error);

    // Libera a string do caminho pois o subprocesso já copiou o que precisava
    g_free(caminho_executavel); 

    if (subprocess) {
        gtk_label_set_text(GTK_LABEL(widgets->lbl_status), "Processando... Aguarde.");
        gtk_spinner_start(GTK_SPINNER(widgets->spinner));
        gtk_widget_set_visible(widgets->btn_open, FALSE);

        g_subprocess_wait_async(subprocess, NULL, on_process_finished, widgets);
        g_object_unref(subprocess);
    } else {
        // Se falhar aqui, não é caminho, é permissão ou DLL faltando
        char *msg_erro_real = g_strdup_printf("Falha no Sistema: %s", error->message);
        gtk_label_set_text(GTK_LABEL(widgets->lbl_status), msg_erro_real);
        
        g_print("Erro crítico ao criar processo: %s\n", error->message);
        
        g_free(msg_erro_real);
        g_clear_error(&error);
    }
}
#define PASTA_DESTINO "." 

static void on_files_selected(GObject *source_object, GAsyncResult *result, gpointer user_data) {
    GtkFileDialog *dialog = GTK_FILE_DIALOG(source_object);
    AppWidgets *widgets = (AppWidgets *)user_data;
    GError *error = NULL;

    GListModel *files = gtk_file_dialog_open_multiple_finish(dialog, result, &error);

    if (files) {
        guint n_items = g_list_model_get_n_items(files);
        
        GPtrArray *args = g_ptr_array_new();
        
        char *caminho_exec = obter_caminho_completo_meu_app();
        g_ptr_array_add(args, caminho_exec); // argv[0]

        // 2. Loop para adicionar todos os PDFs selecionados
        for (guint i = 0; i < n_items; i++) {
            GFile *file = G_FILE(g_list_model_get_item(files, i));
            char *path = g_file_get_path(file);
            
            if (path) {
                g_ptr_array_add(args, path);
            }
            g_object_unref(file);
        }
        
        g_ptr_array_add(args, NULL);

        char **argv = (char **)args->pdata;

        gtk_label_set_text(GTK_LABEL(widgets->lbl_status), "Processando lote de arquivos...");
        gtk_spinner_start(GTK_SPINNER(widgets->spinner));

        GSubprocess *subprocess = g_subprocess_newv((const char * const *)argv, G_SUBPROCESS_FLAGS_NONE, &error);

        if (subprocess) {
            g_subprocess_wait_async(subprocess, NULL, on_process_finished, widgets);
            g_object_unref(subprocess);
        } else {
            g_print("Erro ao iniciar processo: %s\n", error->message);
        }
        g_object_unref(files);
    } 
    else {
        if (error) g_error_free(error);
    }
}

static void on_btn_select_clicked(GtkButton *btn, gpointer user_data) {
    AppWidgets *widgets = (AppWidgets *)user_data;
    GtkFileDialog *dialog = gtk_file_dialog_new();
    gtk_file_dialog_open_mutiple(dialog, GTK_WINDOW(widgets->window), NULL, on_file_selected, widgets);
    g_object_unref(dialog);
}

static void activate(GtkApplication *app, gpointer user_data) {
    AppWidgets *widgets = g_new0(AppWidgets, 1);

    widgets->window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(widgets->window), "Gerador de relatório");
    gtk_window_set_default_size(GTK_WINDOW(widgets->window), 400, 250);

    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);
    gtk_widget_set_margin_top(box, 20);
    gtk_widget_set_margin_bottom(box, 20);
    gtk_widget_set_margin_start(box, 20);
    gtk_widget_set_margin_end(box, 20);
    gtk_window_set_child(GTK_WINDOW(widgets->window), box);

    // Botão Selecionar
    GtkWidget *btn_select = gtk_button_new_with_label("Selecione o arquivo PDF");
    g_signal_connect(btn_select, "clicked", G_CALLBACK(on_btn_select_clicked), widgets);
    gtk_box_append(GTK_BOX(box), btn_select);

    // Spinner (ícone de carregando)
    widgets->spinner = gtk_spinner_new();
    gtk_box_append(GTK_BOX(box), widgets->spinner);

    // Label de Status
    widgets->lbl_status = gtk_label_new("Aguardando seleção...");
    gtk_box_append(GTK_BOX(box), widgets->lbl_status);

    // Botão Abrir Resultado (invisível inicialmente)
    widgets->btn_open = gtk_button_new_with_label("Abrir Planilha Gerada");
    gtk_widget_set_visible(widgets->btn_open, FALSE);
    gtk_widget_set_halign(widgets->btn_open, GTK_ALIGN_CENTER);
    g_signal_connect(widgets->btn_open, "clicked", G_CALLBACK(on_open_clicked), widgets);
    gtk_box_append(GTK_BOX(box), widgets->btn_open);

    // Limpeza de memória ao fechar janela
    g_signal_connect_swapped(widgets->window, "destroy", G_CALLBACK(g_free), widgets);

    gtk_window_present(GTK_WINDOW(widgets->window));
}

int main(int argc, char **argv) {
   

    GtkApplication *app = gtk_application_new("com.exemplo.planilha", 0);
    g_signal_connect(app, "activate", G_CALLBACK(activate), NULL);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);
    return status;
}