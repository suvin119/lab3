#include <gtk/gtk.h>

static void destroy(GtkWidget *widget, gpointer data) {
    gtk_main_quit();
}

int main(int argc, char *argv[]) {
    GtkWidget *window, *vbox;
    GtkWidget *label1, *label2, *label3;

    gtk_init(&argc, &argv);

    // 윈도우 생성 및 설정
    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "GTK+ 레이아웃 실습");
    gtk_window_set_default_size(GTK_WINDOW(window), 300, 180);
    gtk_container_set_border_width(GTK_CONTAINER(window), 20);
    g_signal_connect(window, "destroy", G_CALLBACK(destroy), NULL);

    // 세로 방향 박스 생성
    vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 15);

    // 라벨 3개 생성
    label1 = gtk_label_new("[1단계] 오픈소스 프로젝트 Lab 3");
    label2 = gtk_label_new("[2단계] GTK+ 위젯 및 시그널 실습");
    label3 = gtk_label_new("[3단계] 박스 컨테이너 정렬 테스트");

    // 세로 박스에 순서대로 패킹 후 윈도우에 추가
    gtk_box_pack_start(GTK_BOX(vbox), label1, TRUE, TRUE, 5);
    gtk_box_pack_start(GTK_BOX(vbox), label2, TRUE, TRUE, 5);
    gtk_box_pack_start(GTK_BOX(vbox), label3, TRUE, TRUE, 5);

    gtk_container_add(GTK_CONTAINER(window), vbox);
    gtk_widget_show_all(window);

    gtk_main();
    return 0;
}