#include <gtk/gtk.h>

static void activate(GtkApplication* app, gpointer data)
{
    // Main application window
    GtkWidget* window =
        gtk_application_window_new(app);

    gtk_window_set_title(
        GTK_WINDOW(window),
        "Derg OS"
    );

    gtk_window_set_default_size(
        GTK_WINDOW(window),
        1200,
        675
    );

    // Load the Derg OS stylesheet
    GtkCssProvider* css =
        gtk_css_provider_new();

    gtk_css_provider_load_from_path(
        css,
        "resources/styles/derg.css"
    );

    gtk_style_context_add_provider_for_display(
        gdk_display_get_default(),
        GTK_STYLE_PROVIDER(css),
        GTK_STYLE_PROVIDER_PRIORITY_APPLICATION
    );

    g_object_unref(css);

    // Desktop background
    GtkWidget* picture =
        gtk_picture_new_for_filename(
            "resources/wallpapers/derg-os.png"
        );

    gtk_picture_set_can_shrink(
        GTK_PICTURE(picture),
        TRUE
    );

    gtk_picture_set_content_fit(
        GTK_PICTURE(picture),
        GTK_CONTENT_FIT_COVER
    );

    // Overlay allows us to place widgets over the wallpaper
    GtkWidget* overlay = gtk_overlay_new();

    gtk_overlay_set_child(
        GTK_OVERLAY(overlay),
        picture
    );

    // Welcome card
    GtkWidget* card =
        gtk_box_new(GTK_ORIENTATION_VERTICAL, 12);

    gtk_widget_add_css_class(
        card,
        "welcome-card"
    );

    gtk_widget_set_halign(card, GTK_ALIGN_START);
    gtk_widget_set_valign(card, GTK_ALIGN_END);

    gtk_widget_set_margin_start(card, 45);
    gtk_widget_set_margin_bottom(card, 45);

    // Main heading
    GtkWidget* title =
        gtk_label_new("ወደ DERG OS እንኳን በደህና መጡ");

    gtk_widget_add_css_class(
        title,
        "welcome-title"
    );

    gtk_label_set_xalign(GTK_LABEL(title), 0);

    // Subtitle
    GtkWidget* subtitle =
        gtk_label_new("አዲስ የኢትዮጵያ ዲጂታል ልምድ");

    gtk_widget_add_css_class(
        subtitle,
        "welcome-subtitle"
    );

    gtk_label_set_xalign(GTK_LABEL(subtitle), 0);

    // Version label
    GtkWidget* version =
        gtk_label_new("DERG OS • DEVELOPMENT EDITION");

    gtk_widget_add_css_class(
        version,
        "welcome-accent"
    );

    gtk_label_set_xalign(GTK_LABEL(version), 0);

    // Assemble welcome card
    gtk_box_append(GTK_BOX(card), title);
    gtk_box_append(GTK_BOX(card), subtitle);
    gtk_box_append(GTK_BOX(card), version);

    gtk_overlay_add_overlay(
        GTK_OVERLAY(overlay),
        card
    );

    gtk_window_set_child(
        GTK_WINDOW(window),
        overlay
    );

    gtk_window_present(GTK_WINDOW(window));
}

int main(int argc, char** argv)
{
    GtkApplication* app =
        gtk_application_new(
            "org.dergos.desktop",
            G_APPLICATION_DEFAULT_FLAGS
        );

    g_signal_connect(
        app,
        "activate",
        G_CALLBACK(activate),
        nullptr
    );

    int status = g_application_run(
        G_APPLICATION(app),
        argc,
        argv
    );

    g_object_unref(app);

    return status;
}