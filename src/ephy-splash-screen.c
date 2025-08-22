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

#include "config.h"
#include "ephy-splash-screen.h"

#include <glib/gi18n.h>

#define SPLASH_DURATION 3000  /* 3 seconds */
#define ANIMATION_STEPS 60    /* Smooth animation */

struct _EphySplashScreen {
  AdwWindow parent_instance;

  GtkWidget *main_box;
  GtkWidget *logo_image;
  GtkWidget *title_label;
  GtkWidget *subtitle_label;
  GtkWidget *progress_bar;
  GtkWidget *status_label;
  GtkWidget *version_label;
  
  guint animation_timeout;
  guint close_timeout;
  gdouble progress_value;
  gint animation_step;
};

G_DEFINE_FINAL_TYPE (EphySplashScreen, ephy_splash_screen, ADW_TYPE_WINDOW)

static gboolean
animate_progress (EphySplashScreen *splash)
{
  splash->animation_step++;
  
  /* Smooth progress animation */
  gdouble progress = (gdouble)splash->animation_step / ANIMATION_STEPS;
  
  /* Ease-out animation curve */
  progress = 1.0 - (1.0 - progress) * (1.0 - progress);
  
  gtk_progress_bar_set_fraction (GTK_PROGRESS_BAR (splash->progress_bar), progress);
  
  /* Update status text based on progress */
  if (progress < 0.3) {
    ephy_splash_screen_set_status_text (splash, _("Initializing AI Engine..."));
  } else if (progress < 0.6) {
    ephy_splash_screen_set_status_text (splash, _("Loading WebKit Engine..."));
  } else if (progress < 0.9) {
    ephy_splash_screen_set_status_text (splash, _("Preparing Smart Features..."));
  } else {
    ephy_splash_screen_set_status_text (splash, _("Ready to Browse!"));
  }
  
  /* Continue animation */
  if (splash->animation_step < ANIMATION_STEPS) {
    return G_SOURCE_CONTINUE;
  }
  
  splash->animation_timeout = 0;
  return G_SOURCE_REMOVE;
}

static gboolean
close_splash_screen (EphySplashScreen *splash)
{
  ephy_splash_screen_hide (splash);
  splash->close_timeout = 0;
  return G_SOURCE_REMOVE;
}

static void
ephy_splash_screen_finalize (GObject *object)
{
  EphySplashScreen *splash = EPHY_SPLASH_SCREEN (object);
  
  if (splash->animation_timeout != 0) {
    g_source_remove (splash->animation_timeout);
    splash->animation_timeout = 0;
  }
  
  if (splash->close_timeout != 0) {
    g_source_remove (splash->close_timeout);
    splash->close_timeout = 0;
  }
  
  G_OBJECT_CLASS (ephy_splash_screen_parent_class)->finalize (object);
}

static void
ephy_splash_screen_class_init (EphySplashScreenClass *klass)
{
  GObjectClass *object_class = G_OBJECT_CLASS (klass);
  
  object_class->finalize = ephy_splash_screen_finalize;
}

static void
ephy_splash_screen_init (EphySplashScreen *splash)
{
  GtkWidget *overlay;
  GtkWidget *background;
  GtkCssProvider *css_provider;
  
  /* Window setup */
  gtk_window_set_decorated (GTK_WINDOW (splash), FALSE);
  gtk_window_set_modal (GTK_WINDOW (splash), TRUE);
  gtk_window_set_default_size (GTK_WINDOW (splash), 500, 350);
  gtk_window_set_resizable (GTK_WINDOW (splash), FALSE);
  gtk_window_set_title (GTK_WINDOW (splash), "Uzair AI Studio");
  
  /* Center the window */
  gtk_window_set_position (GTK_WINDOW (splash), GTK_WIN_POS_CENTER);
  
  /* Create overlay for layered content */
  overlay = gtk_overlay_new ();
  adw_window_set_content (ADW_WINDOW (splash), overlay);
  
  /* Background with gradient */
  background = gtk_box_new (GTK_ORIENTATION_VERTICAL, 0);
  gtk_widget_set_hexpand (background, TRUE);
  gtk_widget_set_vexpand (background, TRUE);
  gtk_overlay_set_child (GTK_OVERLAY (overlay), background);
  
  /* Main content box */
  splash->main_box = gtk_box_new (GTK_ORIENTATION_VERTICAL, 20);
  gtk_widget_set_halign (splash->main_box, GTK_ALIGN_CENTER);
  gtk_widget_set_valign (splash->main_box, GTK_ALIGN_CENTER);
  gtk_widget_set_margin_start (splash->main_box, 40);
  gtk_widget_set_margin_end (splash->main_box, 40);
  gtk_widget_set_margin_top (splash->main_box, 40);
  gtk_widget_set_margin_bottom (splash->main_box, 40);
  gtk_overlay_add_overlay (GTK_OVERLAY (overlay), splash->main_box);
  
  /* Logo (using text for now, can be replaced with actual SVG) */
  splash->logo_image = gtk_label_new ("🧠");
  gtk_widget_set_name (splash->logo_image, "splash-logo");
  gtk_box_append (GTK_BOX (splash->main_box), splash->logo_image);
  
  /* Title */
  splash->title_label = gtk_label_new ("UZAIR AI STUDIO");
  gtk_widget_set_name (splash->title_label, "splash-title");
  gtk_label_set_justify (GTK_LABEL (splash->title_label), GTK_JUSTIFY_CENTER);
  gtk_box_append (GTK_BOX (splash->main_box), splash->title_label);
  
  /* Subtitle */
  splash->subtitle_label = gtk_label_new (_("AI-Powered Web Browser"));
  gtk_widget_set_name (splash->subtitle_label, "splash-subtitle");
  gtk_label_set_justify (GTK_LABEL (splash->subtitle_label), GTK_JUSTIFY_CENTER);
  gtk_box_append (GTK_BOX (splash->main_box), splash->subtitle_label);
  
  /* Progress bar */
  splash->progress_bar = gtk_progress_bar_new ();
  gtk_widget_set_name (splash->progress_bar, "splash-progress");
  gtk_widget_set_size_request (splash->progress_bar, 300, -1);
  gtk_box_append (GTK_BOX (splash->main_box), splash->progress_bar);
  
  /* Status label */
  splash->status_label = gtk_label_new (_("Starting up..."));
  gtk_widget_set_name (splash->status_label, "splash-status");
  gtk_label_set_justify (GTK_LABEL (splash->status_label), GTK_JUSTIFY_CENTER);
  gtk_box_append (GTK_BOX (splash->main_box), splash->status_label);
  
  /* Version label */
  splash->version_label = gtk_label_new (_("Version 1.0 - Powered by WebKit & AI"));
  gtk_widget_set_name (splash->version_label, "splash-version");
  gtk_label_set_justify (GTK_LABEL (splash->version_label), GTK_JUSTIFY_CENTER);
  gtk_widget_set_margin_top (splash->version_label, 20);
  gtk_box_append (GTK_BOX (splash->main_box), splash->version_label);
  
  /* Apply CSS styling */
  css_provider = gtk_css_provider_new ();
  gtk_css_provider_load_from_data (css_provider,
    "window {"
    "  background: linear-gradient(135deg, #4A90E2 0%, #00D4AA 100%);"
    "}"
    "#splash-logo {"
    "  font-size: 72px;"
    "  margin-bottom: 10px;"
    "}"
    "#splash-title {"
    "  font-size: 28px;"
    "  font-weight: bold;"
    "  color: white;"
    "  text-shadow: 0 2px 4px rgba(0,0,0,0.3);"
    "  letter-spacing: 2px;"
    "  margin-bottom: 5px;"
    "}"
    "#splash-subtitle {"
    "  font-size: 16px;"
    "  color: rgba(255,255,255,0.9);"
    "  text-shadow: 0 1px 2px rgba(0,0,0,0.3);"
    "  margin-bottom: 20px;"
    "}"
    "#splash-progress {"
    "  border-radius: 10px;"
    "  background: rgba(255,255,255,0.2);"
    "  margin: 10px 0;"
    "}"
    "#splash-progress progress {"
    "  background: linear-gradient(90deg, #00D4AA 0%, #00B894 100%);"
    "  border-radius: 10px;"
    "}"
    "#splash-status {"
    "  font-size: 14px;"
    "  color: rgba(255,255,255,0.8);"
    "  margin-top: 10px;"
    "}"
    "#splash-version {"
    "  font-size: 11px;"
    "  color: rgba(255,255,255,0.6);"
    "  font-style: italic;"
    "}",
    -1
  );
  
  gtk_style_context_add_provider_for_display (
    gdk_display_get_default (),
    GTK_STYLE_PROVIDER (css_provider),
    GTK_STYLE_PROVIDER_PRIORITY_APPLICATION
  );
  
  g_object_unref (css_provider);
}

EphySplashScreen *
ephy_splash_screen_new (void)
{
  return g_object_new (EPHY_TYPE_SPLASH_SCREEN, NULL);
}

void
ephy_splash_screen_show_intro (EphySplashScreen *splash)
{
  g_return_if_fail (EPHY_IS_SPLASH_SCREEN (splash));
  
  /* Reset animation state */
  splash->animation_step = 0;
  splash->progress_value = 0.0;
  
  gtk_progress_bar_set_fraction (GTK_PROGRESS_BAR (splash->progress_bar), 0.0);
  ephy_splash_screen_set_status_text (splash, _("Starting Uzair AI Studio..."));
  
  /* Show the splash screen */
  gtk_window_present (GTK_WINDOW (splash));
  
  /* Start progress animation */
  splash->animation_timeout = g_timeout_add (SPLASH_DURATION / ANIMATION_STEPS,
                                            (GSourceFunc)animate_progress,
                                            splash);
  
  /* Schedule automatic close */
  splash->close_timeout = g_timeout_add (SPLASH_DURATION + 500,
                                        (GSourceFunc)close_splash_screen,
                                        splash);
}

void
ephy_splash_screen_hide (EphySplashScreen *splash)
{
  g_return_if_fail (EPHY_IS_SPLASH_SCREEN (splash));
  
  gtk_window_close (GTK_WINDOW (splash));
}

void
ephy_splash_screen_set_progress (EphySplashScreen *splash,
                                gdouble           progress)
{
  g_return_if_fail (EPHY_IS_SPLASH_SCREEN (splash));
  g_return_if_fail (progress >= 0.0 && progress <= 1.0);
  
  splash->progress_value = progress;
  gtk_progress_bar_set_fraction (GTK_PROGRESS_BAR (splash->progress_bar), progress);
}

void
ephy_splash_screen_set_status_text (EphySplashScreen *splash,
                                   const char       *text)
{
  g_return_if_fail (EPHY_IS_SPLASH_SCREEN (splash));
  g_return_if_fail (text != NULL);
  
  gtk_label_set_text (GTK_LABEL (splash->status_label), text);
}
