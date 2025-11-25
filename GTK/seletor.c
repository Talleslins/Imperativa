#include <gtk/gtk.h>
static void on_file_selected(GObject *source_object,GAsyncResult *result,gpointer user_data)
{
  GError *error = NULL;
  GtkFileDialog *dialog = GTK_FILE_DIALOG(source_object);
  GFile *file = gtk_file_dialog_open_finish(dialog,result,&error);
  
  if(file!=NULL)
  {
    char *path = g_file_get_path(file);
    g_print("Arquivo selecionado com sucesso. \n %s",path);
    g_free(path);
    g_object_unref(file);
  }
  else
  {
    g_print("Operação cancelada ou erro ao selecionar arquivo: %s",error->message);
    g_error_free(error);
  }

}
static void on_button_clicked(GtkButton *button , gpointer user_data)
{
  GtkWindow *parent_window = GTK_WINDOW(user_data);
  GtkFileDialog *dialog = gtk_file_dialog_new();
  gtk_file_dialog_set_title(dialog,"Selecionar arquivo");
  gtk_file_dialog_open(dialog,parent_window,NULL,on_file_selected,NULL);
  g_object_unref(dialog);

}
static void activate(GtkApplication *app, gpointer user_data) 
{
    GtkWidget *window = gtk_application_window_new(app);
    
    
    GtkWidget *button = gtk_button_new_with_label("Abrir Documento");
    
    
    GtkWidget *box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);

    
    gtk_window_set_child(GTK_WINDOW(window), box);
    gtk_window_set_title(GTK_WINDOW(window), "Projeto Pi");
    gtk_window_set_default_size(GTK_WINDOW(window), 300, 300);
    
    
    gtk_widget_set_halign(box, GTK_ALIGN_CENTER);
    gtk_widget_set_valign(box, GTK_ALIGN_CENTER);

    
    g_signal_connect(button, "clicked", G_CALLBACK(on_button_clicked), window);


    gtk_box_append(GTK_BOX(box), button);

    gtk_window_present(GTK_WINDOW(window));
}

int main (int argc, char **argv) 
{
  GtkApplication *app = gtk_application_new ("Projeto.PI.gtk", 0);
  
  g_signal_connect (app, "activate", G_CALLBACK (activate), NULL);
  int status = g_application_run (G_APPLICATION (app), argc, argv);
  g_object_unref (app);
  return status;
}
