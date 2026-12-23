/* SPDX-License-Identifier: GPL-3.0-or-later
 * Copyright (C) 2026 gasb07
 * The short path the system is handed for a pkg whose own path is too long. */
#include "shortpath.h"

#include <stdio.h>
#include <string.h>
#include <strings.h>

int short_pkg_link(const char *dir, const char *tid, const char *kind, const char *path, char *out, size_t n) {
    if (strlen(path) <= SYS_PATH_MAX)
        return 0;
    int l = snprintf(out, n, "%s/%s-%s.pkg", dir, tid, kind);
    /* the link is short by construction; without room for it ps4mount says the real
     * path and the system cuts it, as it would have without the link */
    return l > 0 && (size_t)l < n;
}

static int usb_path(const char *p) {
    return !strncmp(p, "/mnt/usb", 8) && p[8] >= '0' && p[8] <= '7' && p[9] == '/';
}

int usb_renumbered(const char *a, const char *b) {
    return usb_path(a) && usb_path(b) && a[8] != b[8] && !strcmp(a + 9, b + 9);
}

int ext_system_path(const char *path) {
    return !strncmp(path, "/mnt/ext", 8) && path[8] >= '0' && path[8] <= '9' && !strncasecmp(path + 9, "/user", 5) &&
           (!path[14] || path[14] == '/');
}
