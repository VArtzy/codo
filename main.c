#include "gtk/gtkcssprovider.h"
#include <gtk/gtk.h>

int main(int argc, char *argv[]) {
    GtkWidget *window;

    gtk_init(&argc, &argv);

    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Hello My C App");
    gtk_window_set_default_size(GTK_WINDOW(window), 300, 200);

    GtkCssProvider *provider = gtk_css_provider_new();
    gtk_css_provider_load_from_data(provider, "#heading { font-size: 24px; font-weight: bold; }", -1, NULL);
    gtk_style_context_add_provider_for_screen(gdk_screen_get_default(), GTK_STYLE_PROVIDER(provider), GTK_STYLE_PROVIDER_PRIORITY_USER);

    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_container_add(GTK_CONTAINER(window), vbox);

    GtkWidget *heading = gtk_label_new("Todo App");
    gtk_widget_set_name(heading, "heading");
    gtk_box_pack_start(GTK_BOX(vbox), heading, FALSE, FALSE, 10);

    GtkWidget *add_button = gtk_button_new_with_label("Add");
    gtk_widget_set_name(add_button, "button");
    gtk_box_pack_start(GTK_BOX(vbox), add_button, FALSE, FALSE, 10);
    
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}
