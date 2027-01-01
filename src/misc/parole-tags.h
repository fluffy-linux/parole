/*
 * The tags of music files, read by a module that may not be installed.
 *
 * Licensed under the GNU General Public License Version 2
 */

#ifndef __PAROLE_TAGS_H_
#define __PAROLE_TAGS_H_

#include <glib.h>

/* The title of the file, or NULL. */
gchar *parole_tags_title(const gchar *filename);

/* How many seconds the file plays, or 0. */
gint parole_tags_length(const gchar *filename);

#endif
