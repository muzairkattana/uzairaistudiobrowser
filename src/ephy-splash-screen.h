/* -*- Mode: C; tab-width: 2; indent-tabs-mode: nil; c-basic-offset: 2 -*- */
/*
 *  Copyright © 2025 Uzair AI Studio
 *
 *  This file is part of Uzair AI Studio Browser.
 *
 *  Uzair AI Studio Browser is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  Uzair AI Studio Browser is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with Uzair AI Studio Browser.  If not, see <http://www.gnu.org/licenses/>.
 */

#pragma once

#include <adwaita.h>
#include <gtk/gtk.h>

G_BEGIN_DECLS

#define EPHY_TYPE_SPLASH_SCREEN (ephy_splash_screen_get_type())

G_DECLARE_FINAL_TYPE (EphySplashScreen, ephy_splash_screen, EPHY, SPLASH_SCREEN, AdwWindow)

EphySplashScreen *ephy_splash_screen_new             (void);
void              ephy_splash_screen_show_intro      (EphySplashScreen *splash);
void              ephy_splash_screen_hide            (EphySplashScreen *splash);
void              ephy_splash_screen_set_progress    (EphySplashScreen *splash,
                                                      gdouble           progress);
void              ephy_splash_screen_set_status_text (EphySplashScreen *splash,
                                                      const char       *text);

G_END_DECLS
