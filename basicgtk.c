#include <gtk/gtk.h>

// 버튼 클릭 시 프로그램 종료
static void destroy(GtkWidget *widget, gpointer data) {
    gtk_main_quit();
}

int main(int argc, char *argv[]) {
    GtkWidget *window, *button;

    gtk_init(&argc, &argv);

    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "Lab3 GTK+ 실습");
    gtk_window_set_default_size(GTK_WINDOW(window), 320, 160);
    gtk_container_set_border_width(GTK_CONTAINER(window), 30);
    g_signal_connect(window, "destroy", G_CALLBACK(destroy), NULL);

    button = gtk_button_new_with_label("실습 확인 완료 (창 닫기)");
    g_signal_connect(button, "clicked", G_CALLBACK(destroy), NULL);

    gtk_container_add(GTK_CONTAINER(window), button);
    gtk_widget_show(button);
    gtk_widget_show(window);

    gtk_main();
    return 0;
}