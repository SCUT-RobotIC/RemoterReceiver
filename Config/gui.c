//  STEP1 打开当前路径
//  cd D:/docu/redirect/HanDongLab/Receiver2/Config
//  xlの的当前路径  ↑↑↑  

//STEP2 编译代码生成可执行文件
//gcc.exe `pkg-config --cflags gtk4` gui.c -o config.exe `pkg-config --libs gtk4`
#include <gtk/gtk.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// 参数结构体
typedef struct {
    char name[20];
    char value[5];
    char description[50];
} Parameter;

#define data_size           0
#define data_header_length  1
#define data_header_id_1    2
#define data_header_id_2    3
#define data_header_id_3    4
#define data_tail_length    5
#define data_tail_id_1      6
#define data_tail_id_2      7
#define data_tail_id_3      8

#define mode_vesc
// 全局参数数组
Parameter parameters[] = {
    {"dataLength", "", "数据长度"},
    {"dataHeaderLength", "", "数据头长度"},
    {"dataHeaderId1", "", "数据头ID1"},
    {"dataHeaderId2", "", "数据头ID2，无则可以留空"},
    {"dataTailLength", "", "数据尾长度"},
    {"dataTailId1", "", "数据尾ID1"},
    {"dataTailId2", "", "数据尾ID2，无则可以留空"},
    {"emergencyLocation", "", "急停位位置(0~dataLength-1)，注意设置为高8位F为主控RST，低8位F为急停"},
};

#define PARAM_COUNT (sizeof(parameters) / sizeof(parameters[0]))

// 保存所有配置到文件
static void save_all_configs(GtkWidget *widget, gpointer data) {
    GtkEntry **entries = (GtkEntry **)data;
    int success_count = 0;
    
    // 更新参数值
    for (int i = 0; i < PARAM_COUNT; i++) {
        const char *value = gtk_entry_buffer_get_text(gtk_entry_get_buffer(entries[i]));
        if (value) {
            strncpy(parameters[i].value, value, sizeof(parameters[i].value) - 1);
            parameters[i].value[sizeof(parameters[i].value) - 1] = '\0';
            success_count++;
        }
    }
    
    // 写入文件
    FILE *fp = fopen("config.h", "w");
    if (fp) {
        fprintf(fp, "#ifndef CONFIG_H\n");
        fprintf(fp, "#define CONFIG_H\n\n");
        fprintf(fp, "// 最后更新: %s %s\n", __DATE__, __TIME__);
        fprintf(fp, "// 自动生成 - 请勿手动修改\n\n");
        
        // 写入所有参数
    for (int i = 0; i < PARAM_COUNT; i++) {
        if (strlen(parameters[i].value) > 0) {
            if (strncmp(parameters[i].value, "0x", 2) != 0 && strncmp(parameters[i].value, "0X", 2) != 0) {
                // 不是以0x开头，添加0x前缀
                fprintf(fp, "#define %s 0x%s", parameters[i].name, parameters[i].value);
            } else {
                // 已经是0x开头，直接使用
                fprintf(fp, "#define %s %s", parameters[i].name, parameters[i].value);
            }
        }
        else{
            fprintf(fp, "#define %s 0x00", parameters[i].name);
            // 添加注释
        }
        if (strlen(parameters[i].description) > 0) {
            fprintf(fp, "//%s", parameters[i].description);
        } else {
            // 如果没有输入值，写入默认值（如果有）
            fprintf(fp, "//%s", parameters[i].description);
        }
        fprintf(fp, "\n");
    }
        
        fprintf(fp, "\n#endif /* CONFIG_H */\n");
        fclose(fp);
        
        // 显示成功消息
        GtkWidget *dialog = gtk_message_dialog_new(NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_INFO,
            GTK_BUTTONS_OK,
            "配置文件已成功更新！\n"
            "保存了 %d/%zu 个参数到 config.h",
            success_count, PARAM_COUNT);
        gtk_window_set_title(GTK_WINDOW(dialog), "保存成功");
        g_signal_connect(dialog, "response", G_CALLBACK(gtk_window_destroy), NULL);
        gtk_widget_show(dialog);
        
        g_print("配置文件已更新，保存了 %d/%zu 个参数\n", success_count, PARAM_COUNT);
    } else {
        GtkWidget *dialog = gtk_message_dialog_new(NULL,
            GTK_DIALOG_MODAL,
            GTK_MESSAGE_ERROR,
            GTK_BUTTONS_OK,
            "无法写入文件 config.h\n请检查文件权限");
        gtk_window_set_title(GTK_WINDOW(dialog), "错误");
        g_signal_connect(dialog, "response", G_CALLBACK(gtk_window_destroy), NULL);
        gtk_widget_show(dialog);
    }
}

// 关于对话框
static void show_about(GtkWidget *widget, gpointer data) {
    GtkWidget *dialog = gtk_about_dialog_new();
    gtk_about_dialog_set_program_name(GTK_ABOUT_DIALOG(dialog), "多参数配置文件编辑器");
    gtk_about_dialog_set_version(GTK_ABOUT_DIALOG(dialog), "2.0");
    gtk_about_dialog_set_copyright(GTK_ABOUT_DIALOG(dialog), "© 2023 配置文件编辑器");
    gtk_about_dialog_set_comments(GTK_ABOUT_DIALOG(dialog), 
        "用于编辑C语言配置文件的GUI工具\n"
        "支持多个参数一键保存\n"
        "目标文件: config.h");
    gtk_about_dialog_set_website(GTK_ABOUT_DIALOG(dialog), "https://example.com");
    
    g_signal_connect(dialog, "response", G_CALLBACK(gtk_window_destroy), NULL);
    gtk_widget_show(dialog);
}

// 退出程序
static void quit_app(GtkWidget *widget, gpointer data) {
    GtkApplication *app = GTK_APPLICATION(data);
    g_application_quit(G_APPLICATION(app));
}

// 清除所有输入框 - 修复GTK4兼容性
static void clear_all_entries(GtkWidget *widget, gpointer data) {
    GtkEntry **entries = (GtkEntry **)data;
    
    for (int i = 0; i < PARAM_COUNT; i++) {
        // 在GTK4中设置文本的正确方法
        GtkEntryBuffer *buffer = gtk_entry_get_buffer(entries[i]);
        gtk_entry_buffer_set_text(buffer, "", 0);
    }
    
    GtkWidget *dialog = gtk_message_dialog_new(NULL,
        GTK_DIALOG_MODAL,
        GTK_MESSAGE_INFO,
        GTK_BUTTONS_OK,
        "已清除所有输入框");
    gtk_window_set_title(GTK_WINDOW(dialog), "清除完成");
    g_signal_connect(dialog, "response", G_CALLBACK(gtk_window_destroy), NULL);
    gtk_widget_show(dialog);
}

// 应用激活回调
static void on_activate(GtkApplication *app, gpointer user_data) {
    // 创建主窗口
    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "DrSabi的妙妙接收转接板数据包设置工具");
    gtk_window_set_default_size(GTK_WINDOW(window), 1200, 1000);
    
    // 创建主垂直布局
    GtkWidget *main_box = gtk_box_new(GTK_ORIENTATION_VERTICAL, 10);
    gtk_widget_set_margin_start(main_box, 20);
    gtk_widget_set_margin_end(main_box, 20);
    gtk_widget_set_margin_top(main_box, 15);
    gtk_widget_set_margin_bottom(main_box, 15);
    
    // 标题标签
    GtkWidget *title_label = gtk_label_new("多参数C语言配置文件编辑器");
    PangoAttrList *attrs = pango_attr_list_new();
    pango_attr_list_insert(attrs, pango_attr_weight_new(PANGO_WEIGHT_BOLD));
    pango_attr_list_insert(attrs, pango_attr_scale_new(1.4));
    gtk_label_set_attributes(GTK_LABEL(title_label), attrs);
    pango_attr_list_unref(attrs);
    gtk_box_append(GTK_BOX(main_box), title_label);
    
    // 分隔线
    GtkWidget *separator = gtk_separator_new(GTK_ORIENTATION_HORIZONTAL);
    gtk_box_append(GTK_BOX(main_box), separator);
    
    // 说明文本
    GtkWidget *desc_label = gtk_label_new("为每个参数输入值，点击保存按钮将所有参数写入 config.h 文件");
    gtk_label_set_wrap(GTK_LABEL(desc_label), TRUE);
    gtk_widget_set_halign(desc_label, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(main_box), desc_label);
    
    // 创建滚动窗口用于容纳所有参数
    GtkWidget *scrolled_window = gtk_scrolled_window_new();
    gtk_scrolled_window_set_policy(GTK_SCROLLED_WINDOW(scrolled_window),
                                  GTK_POLICY_NEVER,
                                  GTK_POLICY_AUTOMATIC);
    gtk_scrolled_window_set_min_content_height(GTK_SCROLLED_WINDOW(scrolled_window),900);
    
    // 参数容器
    GtkWidget *params_container = gtk_box_new(GTK_ORIENTATION_VERTICAL, 8);
    gtk_widget_set_margin_start(params_container, 5);
    gtk_widget_set_margin_end(params_container, 5);
    gtk_widget_set_margin_top(params_container, 10);
    gtk_widget_set_margin_bottom(params_container, 10);
    
    // 动态分配存储输入框指针的数组
    GtkEntry **entries = g_malloc(sizeof(GtkEntry *) * PARAM_COUNT);
    
    // 为每个参数创建输入框
    for (int i = 0; i < PARAM_COUNT; i++) {
        // 每个参数的框架
        char frame_title[100];
        snprintf(frame_title, sizeof(frame_title), "%s - %s", 
                parameters[i].name, parameters[i].description);
        
        GtkWidget *frame = gtk_frame_new(frame_title);
        GtkWidget *frame_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
        gtk_widget_set_margin_start(frame_box, 10);
        gtk_widget_set_margin_end(frame_box, 10);
        gtk_widget_set_margin_top(frame_box, 10);
        gtk_widget_set_margin_bottom(frame_box, 10);
        gtk_frame_set_child(GTK_FRAME(frame), frame_box);
        
        // 参数名标签
        char param_label[60];
        snprintf(param_label, sizeof(param_label), "%s:", parameters[i].name);
        GtkWidget *label = gtk_label_new(param_label);
        gtk_widget_set_size_request(label, 120, -1);
        gtk_widget_set_halign(label, GTK_ALIGN_START);
        gtk_box_append(GTK_BOX(frame_box), label);
        
        // 输入框
        GtkWidget *entry = gtk_entry_new();

        // 根据参数类型设置占位符
        if (strstr(parameters[i].description, "data_size")) {
            gtk_entry_set_placeholder_text(GTK_ENTRY(entry), "12");
        } else if (strstr(parameters[i].description, "data_header_length")) {
            gtk_entry_set_placeholder_text(GTK_ENTRY(entry), "1~3");
        } else if (strstr(parameters[i].description, "data_header_id_1")) {
            gtk_entry_set_placeholder_text(GTK_ENTRY(entry), "0x01");
        } else if (strstr(parameters[i].description, "data_header_id_2")) {
            gtk_entry_set_placeholder_text(GTK_ENTRY(entry), "0xFF");
        }else if (strstr(parameters[i].description, "data_tail_length")) {
            gtk_entry_set_placeholder_text(GTK_ENTRY(entry), "1~3");
        } else if (strstr(parameters[i].description, "data_tail_id_1")) {
            gtk_entry_set_placeholder_text(GTK_ENTRY(entry), "0xFF");
        } else if (strstr(parameters[i].description, "data_tail_id_2")) {
            gtk_entry_set_placeholder_text(GTK_ENTRY(entry), "0xFF");
        } else if (strstr(parameters[i].description, "emergencyLocation")) {
            gtk_entry_set_placeholder_text(GTK_ENTRY(entry), "0~11");
        }
        
        gtk_box_append(GTK_BOX(frame_box), entry);
        gtk_widget_set_hexpand(entry, TRUE);
        
        // 保存输入框指针
        entries[i] = GTK_ENTRY(entry);
        
        // 将框架添加到容器
        gtk_box_append(GTK_BOX(params_container), frame);
    }
    
    // 设置滚动窗口的内容
    gtk_scrolled_window_set_child(GTK_SCROLLED_WINDOW(scrolled_window), params_container);
    gtk_box_append(GTK_BOX(main_box), scrolled_window);
    
    // 按钮区域
    GtkWidget *button_box = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 10);
    gtk_widget_set_halign(button_box, GTK_ALIGN_CENTER);
    
    // 保存按钮
    GtkWidget *save_button = gtk_button_new_with_label("保存所有配置");
    gtk_widget_add_css_class(save_button, "suggested-action");
    g_signal_connect(save_button, "clicked", G_CALLBACK(save_all_configs), entries);
    gtk_box_append(GTK_BOX(button_box), save_button);
    
    // 清除按钮
    GtkWidget *clear_button = gtk_button_new_with_label("清除所有");
    g_signal_connect(clear_button, "clicked", G_CALLBACK(clear_all_entries), entries);
    gtk_box_append(GTK_BOX(button_box), clear_button);
    
    // 关于按钮
    GtkWidget *about_button = gtk_button_new_with_label("关于");
    g_signal_connect(about_button, "clicked", G_CALLBACK(show_about), NULL);
    gtk_box_append(GTK_BOX(button_box), about_button);
    
    // 退出按钮
    GtkWidget *quit_button = gtk_button_new_with_label("退出");
    g_signal_connect(quit_button, "clicked", G_CALLBACK(quit_app), app);
    gtk_box_append(GTK_BOX(button_box), quit_button);
    
    gtk_box_append(GTK_BOX(main_box), button_box);
    
    // 状态栏
    GtkWidget *status_label = gtk_label_new("就绪 - 可编辑多个参数");
    gtk_widget_set_halign(status_label, GTK_ALIGN_START);
    gtk_box_append(GTK_BOX(main_box), status_label);
    
    // 版权信息
    GtkWidget *copyright_label = gtk_label_new("© 2023 DrSabi的妙妙工具");
    gtk_widget_set_opacity(copyright_label, 0.6);
    gtk_widget_set_halign(copyright_label, GTK_ALIGN_END);
    gtk_box_append(GTK_BOX(main_box), copyright_label);
    
    // 设置窗口内容
    gtk_window_set_child(GTK_WINDOW(window), main_box);
    
    // 窗口关闭时释放内存
    g_signal_connect(window, "destroy", G_CALLBACK(g_free), entries);
    
    // 显示窗口
    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char *argv[]) {
    // 创建应用
    GtkApplication *app;
    int status;
    
    app = gtk_application_new("com.example.multiconfigeditor", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);
    
    // 运行应用
    status = g_application_run(G_APPLICATION(app), argc, argv);
    
    // 清理
    g_object_unref(app);
    
    return status;
}