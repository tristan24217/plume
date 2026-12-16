#ifndef SCREEN_H
#define SCREEN_H

#include "output.h"
#include "editor.h"

#define PLUME_VERSION "0.1.0-dev"

void screen_draw(t_output *out, const t_editor *editor);

#endif
