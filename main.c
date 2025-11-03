#include "gtk/gtkcssprovider.h"
#include <gtk/gtk.h>
#include <stdio.h>
#include <string.h>

#define MAX_TASKS 100

typedef struct {
    char text[256];
    _Bool done;
} Task;

typedef struct {
    GtkWidget *entry;
    GtkWidget *task_list;
} AddTaskContext;

Task tasks[MAX_TASKS];
int task_count = 0;

void save_tasks() {
    FILE *f = fopen("tasks.txt", "w");
    for (int i = 0; i < task_count; i++) {
        fprintf(f, "%d|%s\n", tasks[i].done, tasks[i].text);
    }
    fclose(f);
}

void load_tasks() {
    FILE *f = fopen("tasks.txt", "r");
    if (!f) return;
    while (fscanf(f, "%d|%255[^\n]\n", (int *)&tasks[task_count].done, tasks[task_count].text) == 2) {
        task_count++;
    }
    fclose(f);
}

void clear() {
    save_tasks();
    gtk_main_quit();
}

void clear_task_list(GtkWidget *task_list) {
    GList *child = gtk_container_get_children(GTK_CONTAINER(task_list));
    for (GList *iter = child; iter != NULL; iter = g_list_next(iter)) {
        gtk_widget_destroy(GTK_WIDGET(iter->data));
    }
    g_list_free(child);
};

void on_task_toggled(GtkToggleButton *toggle, gpointer data) {
    int idx = GPOINTER_TO_INT(data);
    tasks[idx].done = gtk_toggle_button_get_active(toggle);
}

void render_tasks(GtkWidget *task_list) {
    clear_task_list(task_list);

    for (int i = 0; i < task_count; i++) {
        GtkWidget *row = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);

        GtkWidget *check_button = gtk_check_button_new_with_label(tasks[i].text);
        gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(check_button), tasks[i].done);

        g_signal_connect(check_button, "toggled", G_CALLBACK(on_task_toggled), GINT_TO_POINTER(i));

        gtk_box_pack_start(GTK_BOX(row), check_button, TRUE, TRUE, 0);
        gtk_box_pack_start(GTK_BOX(task_list), row, FALSE, FALSE, 0);
    }

    gtk_widget_show_all(task_list);
};

void add_task(const char *text) {
    strcpy(tasks[task_count].text, text);
    tasks[task_count].done = FALSE;
    task_count++;
}

void on_add_click(GtkWidget *widget, gpointer data) {
    AddTaskContext *ctx = (AddTaskContext *)data;
    const gchar *text = gtk_entry_get_text(GTK_ENTRY(ctx->entry));
    add_task(text);
    gtk_entry_set_text(GTK_ENTRY(ctx->entry), "");
    render_tasks(ctx->task_list);
};

int main(int argc, char *argv[]) {
    GtkWidget *window;

    gtk_init(&argc, &argv);
    load_tasks();

    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Codo");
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

    GtkWidget *task_list = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);

    gtk_box_pack_start(GTK_BOX(vbox), heading, FALSE, FALSE, 10);
    gtk_box_pack_start(GTK_BOX(vbox), entry, FALSE, FALSE, 10);
    gtk_box_pack_start(GTK_BOX(vbox), add_button, FALSE, FALSE, 10);
    gtk_box_pack_start(GTK_BOX(vbox), task_list, TRUE, TRUE, 0);
    render_tasks(task_list);

    AddTaskContext *ctx = g_malloc(sizeof(AddTaskContext));
    ctx->entry = entry;
    ctx->task_list = task_list;
    
    g_signal_connect(add_button, "clicked", G_CALLBACK(on_add_click), ctx);
    g_signal_connect(window, "destroy", G_CALLBACK(clear), NULL);

    gtk_widget_show_all(window);
    gtk_main();

    return 0;
}
