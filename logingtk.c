#include <gtk/gtk.h>
#include <stdio.h>
#include <string.h>

const char *password = "1234";

void quit(GtkWidget *window, gpointer data) {
    gtk_main_quit();
}

// 패스워드 입력 후 enter 키를 누르면 실행되는 콜백 함수
void input_completed(GtkWidget *entry, gpointer data) {
    const char *text = gtk_entry_get_text(GTK_ENTRY(entry));
    if (strcmp(text, password) == 0)
        gtk_label_set_text(GTK_LABEL(data), "인증 성공");
    else
        gtk_label_set_text(GTK_LABEL(data), "비밀번호가 일치하지 않습니다.");
}

int main(int argc, char *argv[]) {
    GtkWidget *window;
    GtkWidget *user_label, *passwd_label;
    GtkWidget *user_entry, *passwd_entry;
    GtkWidget *message_label;
    GtkWidget *user_hbox, *passwd_hbox;
    GtkWidget *vbox;

    gtk_init(&argc, &argv);

    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "시스템 사용자 인증");
    gtk_window_set_position(GTK_WINDOW(window), GTK_WIN_POS_CENTER);
    gtk_window_set_default_size(GTK_WINDOW(window), 340, 200);
    gtk_container_set_border_width(GTK_CONTAINER(window), 20);
    g_signal_connect(window, "destroy", G_CALLBACK(quit), NULL);

    user_label = gtk_label_new("학번 / ID :");
    gtk_widget_set_size_request(user_label, 75, -1);

    gtk_widget_set_size_request(passwd_label, 75, -1);

    user_entry = gtk_entry_new();
    passwd_entry = gtk_entry_new();
    gtk_entry_set_visibility(GTK_ENTRY(passwd_entry), FALSE); // 비밀번호 마스킹 처리

    message_label = gtk_label_new("id와 비밀번호 입력 후 Enter 입력");

    // 비밀번호 입력창 엔터 시그널 연결
    g_signal_connect(passwd_entry, "activate", G_CALLBACK(input_completed), message_label);

    user_hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    passwd_hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);

    gtk_box_pack_start(GTK_BOX(user_hbox), user_label, FALSE, FALSE, 5);
    gtk_box_pack_start(GTK_BOX(user_hbox), user_entry, TRUE, TRUE, 5);

    gtk_box_pack_start(GTK_BOX(passwd_hbox), passwd_label, FALSE, FALSE, 5);
    gtk_box_pack_start(GTK_BOX(passwd_hbox), passwd_entry, TRUE, TRUE, 5);

    gtk_box_pack_start(GTK_BOX(vbox), user_hbox, FALSE, FALSE, 5);
    gtk_box_pack_start(GTK_BOX(vbox), passwd_hbox, FALSE, FALSE, 5);
    gtk_box_pack_start(GTK_BOX(vbox), message_label, TRUE, FALSE, 10);

    gtk_container_add(GTK_CONTAINER(window), vbox);
    gtk_widget_show_all(window);

    gtk_main();
    return 0;
}