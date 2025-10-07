#include "main.h"
#include "rpcc_api.h"
#include "state.h"
#include "stack-appearance.h"
#include "stack-lang.h"
#include "stack-mouse.h"
#include "update.h"
#include "xml.h"

static struct state state;
static GtkWidget *root_appearance = NULL;
static GtkWidget *root_mouse = NULL;
static GtkWidget *root_language = NULL;

void
init_plugin(void)
{
	internal_init(&state);

	root_appearance = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
	stack_appearance_fill_content(&state, root_appearance);
	gtk_widget_show_all(root_appearance);

	root_mouse = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
	stack_mouse_fill_content(&state, root_mouse);
	gtk_widget_show_all(root_mouse);

	root_language = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
	stack_lang_fill_content(&state, root_language);
	gtk_widget_show_all(root_language);
}

int
plugin_tabs(void)
{
	return 3;
}

const char *
tab_name(int tab)
{
	switch(tab) {
	case 0:
		return "Appearance";
	case 1:
		return "Mouse & Touchpad";
	case 2:
		return "Language & Region";
	default:
		return "Unknown";
	}
}

const char *
tab_id(int tab)
{
	/* Todo: maybe implement */
	return NULL;
}

GtkWidget *
get_tab(int tab)
{
	switch(tab) {
	case 0:
		return root_appearance;
	case 1:
		return root_mouse;
	case 2:
		return root_language;
	default:
		abort();
	};
}

const char *
icon_name(int tab)
{
	return "labwc";
}

gboolean
reboot_needed(void)
{
	return FALSE;
}

void
free_plugin(void)
{
	internal_clean_up();
}
