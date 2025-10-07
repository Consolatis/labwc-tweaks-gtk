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

typedef void (*init_func_t)(struct state *state, GtkWidget *parent);

static GtkWidget *
init_tab(init_func_t init_func)
{
	GtkWidget *parent = gtk_box_new(GTK_ORIENTATION_VERTICAL, 0);
	init_func(&state, parent);
	GtkWidget *btn = gtk_button_new_with_label(_("Apply"));
	g_signal_connect(btn, "clicked", G_CALLBACK(update), &state);
	gtk_box_pack_start(GTK_BOX(parent), btn, FALSE, TRUE, 5);
	gtk_widget_show_all(parent);
	return parent;
}

void
init_plugin(void)
{
	internal_init(&state);

	root_appearance = init_tab(stack_appearance_fill_content);
	root_mouse = init_tab(stack_mouse_fill_content);
	root_language = init_tab(stack_lang_fill_content);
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
