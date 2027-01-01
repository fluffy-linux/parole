/*
 * The functions of the module libparole-taglib.so (parole-taglib.c), which
 * alone needs TagLib.  Parole calls them through parole-tags.c.
 *
 * Licensed under the GNU General Public License Version 2
 */

#ifndef __PAROLE_TAGLIB_H_
#define __PAROLE_TAGLIB_H_

#include <gmodule.h>

/* The title in the tags of the file, without spaces around it, or NULL. */
G_MODULE_EXPORT gchar *parole_taglib_title(const gchar *filename);

/* How many seconds the file plays, or 0. */
G_MODULE_EXPORT gint parole_taglib_length(const gchar *filename);

#endif
