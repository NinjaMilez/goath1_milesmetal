/*
GOAT_SUBMENU.INC

One-level Settings submenu page selection.  It deliberately has no menu or
engine dependencies so the Settings screen supplies row visibility itself.
*/

#include <string.h>

/* the greatest number of distinct submenu links listed on one tab */
#define GOAT_SUBMENU_MOST 32

struct goat_submenu_row
{
	short tab;
	char const *submenu;
	int shown;
};

struct goat_submenu_entry
{
	short spec;
	int link;
};

struct goat_submenu
{
	char const *name;
	int back;
};

/* whether a row's submenu name is absent */
static int goat_submenu_empty(char const *name)
{
	return name == NULL || name[0] == '\0';
}

/* whether name has already produced a link on this tab page */
static int goat_submenu_seen(char const *const *names, short count, char const *name)
{
	short i;

	for (i = 0; i < count; i++)
		if (strcmp(names[i], name) == 0)
			return 1;
	return 0;
}

/* list the plain rows and first visible submenu links for one Settings page */
static short goat_submenu_list(struct goat_submenu_row const *rows, short count, short tab, char const *name,
	struct goat_submenu_entry *out, short most)
{
	char const *seen[GOAT_SUBMENU_MOST];
	short i;
	short listed;
	short used;
	int tab_page;

	if (rows == NULL || out == NULL || count <= 0 || most <= 0)
		return 0;
	tab_page = goat_submenu_empty(name);
	listed = 0;
	used = 0;
	for (i = 0; i < count && listed < most; i++)
	{
		if (rows[i].tab != tab || !rows[i].shown)
			continue;
		if (!tab_page)
		{
			if (!goat_submenu_empty(rows[i].submenu) && strcmp(rows[i].submenu, name) == 0)
			{
				out[listed].spec = i;
				out[listed].link = 0;
				listed++;
			}
			continue;
		}
		if (goat_submenu_empty(rows[i].submenu))
		{
			out[listed].spec = i;
			out[listed].link = 0;
			listed++;
			continue;
		}
		if (goat_submenu_seen(seen, used, rows[i].submenu))
			continue;
		/* More than GOAT_SUBMENU_MOST submenu names are not listed. */
		if (used == GOAT_SUBMENU_MOST)
			continue;
		seen[used++] = rows[i].submenu;
		out[listed].spec = i;
		out[listed].link = 1;
		listed++;
	}
	return listed;
}

/* return the focus jump that opens a listed submenu link */
static short goat_submenu_enter(struct goat_submenu_entry const *link)
{
	if (link == NULL || !link->link)
		return 0;
	return (short)(link->spec + 1);
}

/* leave an open submenu and focus its link on the parent tab page */
static short goat_submenu_leave(struct goat_submenu *s, struct goat_submenu_row const *rows, short count, short tab)
{
	short i;

	if (s == NULL || goat_submenu_empty(s->name))
		return 0;
	s->back = 1;
	if (rows == NULL || count <= 0)
		return 0;
	for (i = 0; i < count; i++)
		if (rows[i].tab == tab && rows[i].shown && !goat_submenu_empty(rows[i].submenu) && strcmp(rows[i].submenu, s->name) == 0)
			return (short)(i + 1);
	return 0;
}

/* derive the current page from a normal or submenu-opening focus jump */
static void goat_submenu_refocus(struct goat_submenu *s, struct goat_submenu_row const *rows, short count, short jump)
{
	short spec;

	if (s == NULL)
		return;
	if (s->back)
	{
		s->back = 0;
		s->name = NULL;
		return;
	}
	if (rows != NULL && jump > 0 && jump - 1 < count)
	{
		spec = (short)(jump - 1);
		if (!goat_submenu_empty(rows[spec].submenu))
		{
			s->name = rows[spec].submenu;
			return;
		}
	}
	s->name = NULL;
}

/* whether spec belongs to the named submenu */
static int goat_submenu_member(struct goat_submenu_row const *rows, short spec, char const *name)
{
	if (rows == NULL || spec < 0 || goat_submenu_empty(name) || goat_submenu_empty(rows[spec].submenu))
		return 0;
	return strcmp(rows[spec].submenu, name) == 0;
}
