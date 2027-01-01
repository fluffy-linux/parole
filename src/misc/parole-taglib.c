/*
 * What Parole asks TagLib for, in a module of its own, so that Parole can be
 * installed without TagLib.
 *
 * Licensed under the GNU General Public License Version 2
 */

#include <taglib/tag_c.h>

#include "src/misc/parole-taglib.h"

gchar *parole_taglib_title(const gchar *filename) {
    TagLib_File *file = taglib_file_new(filename);
    TagLib_Tag *tag;
    gchar *title = NULL;

    if (!file)
        return NULL;

    tag = taglib_file_tag(file);
    if (tag) {
        gchar *stripped = taglib_tag_title(tag);

        if (stripped && *g_strstrip(stripped))
            title = g_strdup(stripped);
        taglib_tag_free_strings();
    }
    taglib_file_free(file);

    return title;
}

gint parole_taglib_length(const gchar *filename) {
    TagLib_File *file = taglib_file_new(filename);
    const TagLib_AudioProperties *properties;
    gint length = 0;

    if (!file)
        return 0;

    properties = taglib_file_audioproperties(file);
    if (properties)
        length = taglib_audioproperties_length(properties);
    taglib_file_free(file);

    return length;
}
