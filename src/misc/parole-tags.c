/*
 * The tags of music files, read by a module that is opened at the first
 * question.  Without it no file has a title or a length, as without TagLib
 * when Parole was built.
 *
 * Licensed under the GNU General Public License Version 2
 */

#include <dlfcn.h>

#include "src/misc/parole-tags.h"
#include "src/misc/parole-taglib.h"

#define MODULE "libparole-taglib.so"

/* What may be opened, said to who reads the program without running it:
 * https://uapi-group.org/specifications/specs/elf_dlopen_metadata/ */
#define DLOPEN_NOTE \
    "[{\"feature\":\"taglib\",\"description\":\"titles and lengths in the playlist\"," \
    "\"priority\":\"recommended\",\"soname\":[\"" MODULE "\"]}]"
static const struct {
    guint32 namesz, descsz, type;
    char name[4];
    _Alignas(4) char desc[sizeof DLOPEN_NOTE];
} dlopen_note __attribute__((used, section(".note.dlopen"), aligned(4))) =
    { 4, sizeof DLOPEN_NOTE, 0x407c0c0a, "FDO", DLOPEN_NOTE };

static gpointer module_open(gpointer data) {
    return dlopen(MODULE, RTLD_NOW);
}

/* The module's function of that name, or NULL. */
static gpointer module_function(const gchar *name) {
    static GOnce once = G_ONCE_INIT;
    gpointer module = g_once(&once, module_open, NULL);

    return module ? dlsym(module, name) : NULL;
}

gchar *parole_tags_title(const gchar *filename) {
    __typeof__(&parole_taglib_title) title = module_function("parole_taglib_title");

    return title ? title(filename) : NULL;
}

gint parole_tags_length(const gchar *filename) {
    __typeof__(&parole_taglib_length) length = module_function("parole_taglib_length");

    return length ? length(filename) : 0;
}
