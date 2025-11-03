#include "gtk/gtkcssprovider.h"
#include <gtk/gtk.h>
#include <string.h>

#define MAX_TASKS 100

typedef struct {
    char text[256];
    _Bool done;
} Task;

Task tasks[MAX_TASKS];
int task_count = 0;

void add_task(const char *text) {
    strcpy(tasks[task_count].text, text);
    tasks[task_count].done = FALSE;
    task_count++;
}

void on_add_click(GtkWidget *widget, gpointer data) {
    GtkWidget *entry = GTK_WIDGET(data);
    const gchar *text = gtk_entry_get_text(GTK_ENTRY(entry));
    add_task(text);
    gtk_entry_set_text(GTK_ENTRY(entry), "");
};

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

    GtkWidget *add_button = gtk_button_new_with_label("Add");
    gtk_widget_set_name(add_button, "button");

    GtkWidget *entry = gtk_entry_new();
    gtk_widget_set_name(entry, "input");
    gtk_entry_set_placeholder_text(GTK_ENTRY(entry), "Add a new task...");
    const gchar *task = gtk_entry_get_text(GTK_ENTRY(entry));

    gtk_box_pack_start(GTK_BOX(vbox), heading, FALSE, FALSE, 10);
    gtk_box_pack_start(GTK_BOX(vbox), entry, FALSE, FALSE, 10);
    gtk_box_pack_start(GTK_BOX(vbox), add_button, FALSE, FALSE, 10);
    
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);
    g_signal_connect(add_button, "clicked", G_CALLBACK(on_add_click), entry);

    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}
