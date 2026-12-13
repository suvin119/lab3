#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>

GtkWidget *window; 
GtkWidget *text_view;

// 열기 버튼 클릭 시 실행되는 콜백 함수
static void on_open_clicked(GtkWidget *widget, gpointer data) {
    GtkWidget *dialog = gtk_file_chooser_dialog_new(
        "파일 열기", GTK_WINDOW(window), GTK_FILE_CHOOSER_ACTION_OPEN,
        "취소", GTK_RESPONSE_CANCEL, "열기", GTK_RESPONSE_ACCEPT, NULL);

    // 사용자가 파일을 선택하고 열기를 눌렀을 때
    if (gtk_dialog_run(GTK_DIALOG(dialog)) == GTK_RESPONSE_ACCEPT) {
        char *filename = gtk_file_chooser_get_filename(GTK_FILE_CHOOSER(dialog));
        gchar *content = NULL;

        // 선택한 파일의 전체 내용을 문자열(content)로 읽어오기
        if (g_file_get_contents(filename, &content, NULL, NULL)) {
            GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(text_view));
            gtk_text_buffer_set_text(buffer, content, -1);
            g_free(content);
        }
        g_free(filename);
    }
    gtk_widget_destroy(dialog);
}

// 저장 버튼 클릭 시 실행되는 콜백 함수
static void on_save_clicked(GtkWidget *widget, gpointer data) {
    // 파일 선택 대화상자(저장 모드) 생성
    GtkWidget *dialog = gtk_file_chooser_dialog_new(
        "파일 저장", GTK_WINDOW(window), GTK_FILE_CHOOSER_ACTION_SAVE,
        "취소", GTK_RESPONSE_CANCEL, "저장", GTK_RESPONSE_ACCEPT, NULL);

    // 사용자가 경로/파일명을 지정하고 저장을 눌렀을 때
    if (gtk_dialog_run(GTK_DIALOG(dialog)) == GTK_RESPONSE_ACCEPT) {
        char *filename = gtk_file_chooser_get_filename(GTK_FILE_CHOOSER(dialog));
        GtkTextBuffer *buffer = gtk_text_view_get_buffer(GTK_TEXT_VIEW(text_view));
        GtkTextIter start, end;

        // 버퍼의 시작 위치와 끝 위치를 구해 전체 텍스트 추출
        gtk_text_buffer_get_bounds(buffer, &start, &end);
        gchar *content = gtk_text_buffer_get_text(buffer, &start, &end, FALSE);

        g_file_set_contents(filename, content, -1, NULL);

        g_free(content);
        g_free(filename);
    }
    gtk_widget_destroy(dialog);
}

int main(int argc, char *argv[]) {
    gtk_init(&argc, &argv);

    window = gtk_window_new(GTK_WINDOW_TOPLEVEL);
    gtk_window_set_title(GTK_WINDOW(window), "GTK+ 파일 편집기");
    gtk_window_set_default_size(GTK_WINDOW(window), 500, 400);
    g_signal_connect(window, "destroy", G_CALLBACK(gtk_main_quit), NULL);

    GtkWidget *vbox = gtk_box_new(GTK_ORIENTATION_VERTICAL, 5);
    GtkWidget *hbox = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 5);

    GtkWidget *open_btn = gtk_button_new_with_label("열기");
    GtkWidget *save_btn = gtk_button_new_with_label("저장");
    // 클릭 시그널 연결
    g_signal_connect(open_btn, "clicked", G_CALLBACK(on_open_clicked), NULL);
    g_signal_connect(save_btn, "clicked", G_CALLBACK(on_save_clicked), NULL);

    gtk_box_pack_start(GTK_BOX(hbox), open_btn, FALSE, FALSE, 5);
    gtk_box_pack_start(GTK_BOX(hbox), save_btn, FALSE, FALSE, 5);

    GtkWidget *scrolled = gtk_scrolled_window_new(NULL, NULL);
    text_view = gtk_text_view_new();
    gtk_container_add(GTK_CONTAINER(scrolled), text_view);

    gtk_box_pack_start(GTK_BOX(vbox), hbox, FALSE, FALSE, 5);
    gtk_box_pack_start(GTK_BOX(vbox), scrolled, TRUE, TRUE, 5);

    gtk_container_add(GTK_CONTAINER(window), vbox);
    gtk_widget_show_all(window);

    gtk_main();
    return 0;
}