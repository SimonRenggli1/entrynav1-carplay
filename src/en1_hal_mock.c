/* entrynav1-carplay: mock hardware layer. Stands in for the head unit's display, sound, controller, touchscreen
 * and car audio source (the functions entry-carplay's cp_*_evo.c files provide on the EntryNav2), so that the
 * CarPlay core links and runs with no head unit. Nothing here talks to hardware.
 * SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Simon Renggli
 */
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "cp.h"
#include "en1_hal_mock.h"

struct en1_mock g_en1_mock;

/* ---- display ---- */

/* HYPOTHESIS: the F46's 8.8" panel is 1280x480 as on the EntryNav2 8.8"; not read from an EntryNav1 yet */
int display_screen_size(unsigned* w, unsigned* h)
{
    *w = 1280;
    *h = 480;
    return 0;
}

int display_child_open(unsigned w, unsigned h)
{
    say("mock display: open %ux%u", w, h);
    g_en1_mock.display_open = 1;
    g_en1_mock.display_w = w;
    g_en1_mock.display_h = h;
    return 0;
}

void display_child_au(const unsigned char* params, unsigned pn, const unsigned char* au, unsigned an, int key)
{
    (void)params, (void)au;
    if (!g_en1_mock.display_open)
        return;
    ++g_en1_mock.access_units;
    g_en1_mock.key_frames += key ? 1 : 0;
    g_en1_mock.video_bytes += pn + an;
}

void display_child_close(void)
{
    say("mock display: closed after %u access units", g_en1_mock.access_units);
    g_en1_mock.display_open = 0;
}

void display_close(void) { display_child_close(); }

int display_file(const char* path, unsigned w, unsigned h, int seconds)
{
    (void)path, (void)w, (void)h, (void)seconds;
    say("mock display: --show needs a real screen");
    return -1;
}

int display_pipe(unsigned w, unsigned h)
{
    (void)w, (void)h;
    return -1;
}

/* ---- sound ---- */

int alsa_load(void) { return 0; }

void alsa_out_init(struct alsa_out* o, const char* name, unsigned rate, unsigned channels)
{
    memset(o, 0, sizeof(*o));
    o->name = name;
    o->rate = rate;
    o->channels = channels;
}

int alsa_out_open(struct alsa_out* o)
{
    o->pcm = o;
    ++o->opens;
    return 0;
}

int alsa_out_write(struct alsa_out* o, const short* pcm, unsigned frames)
{
    (void)pcm;
    o->frames += frames;
    g_en1_mock.pcm_frames += frames;
    if (o->rate)
        sleep_ms(frames * 1000 / o->rate);   /* the core counts on the output taking the sound at its own rate */
    return 0;
}

void alsa_out_close(struct alsa_out* o) { o->pcm = 0; }

/* the microphone: silence at the asked rate */
static unsigned g_mic_rate;

void* alsa_in_open(const char* name, unsigned rate, unsigned channels)
{
    (void)name, (void)channels;
    g_mic_rate = rate;
    return &g_mic_rate;
}

int alsa_in_read(void* pcm, short* buf, unsigned frames)
{
    (void)pcm;
    memset(buf, 0, frames * sizeof(short));   /* shortcut: one channel only, widen when a stereo mic is asked for */
    if (g_mic_rate)
        sleep_ms(frames * 1000 / g_mic_rate);
    return (int)frames;
}

void alsa_in_close(void* pcm) { (void)pcm; }

double mean_square_db(double ms) { return ms <= 1e-12 ? -99 : 10 * log10(ms); }

void level_start(const char* name) { (void)name; }
void level_stop(void) {}

int audio_tone_test(const char* out_name, const char* level_name, int seconds)
{
    (void)out_name, (void)level_name, (void)seconds;
    return -1;
}

int audio_route_test(const char* out_name, int seconds)
{
    (void)out_name, (void)seconds;
    return -1;
}

/* ---- the car's audio routing: a car that grants what is asked, or refuses all (g_en1_mock.refuse_routes) ---- */

static int g_want[2];

int car_audio_start(void) { return 0; }

void car_audio_stop(void) { memset(g_want, 0, sizeof(g_want)); }

void source_want(int which, int on)
{
    if (which == 0 || which == 1)
        g_want[which] = on;
}

int source_held(int which) { return (which == 0 || which == 1) && g_want[which] && !g_en1_mock.refuse_routes; }
int source_refused(int which) { return (which == 0 || which == 1) && g_want[which] && g_en1_mock.refuse_routes; }
int source_taken(int which) { (void)which; return 0; }

void source_track(const char* title, const char* artist, const char* album)
{
    say("mock source: track \"%s\" / \"%s\" / \"%s\"", title ? title : "", artist ? artist : "", album ? album : "");
    ++g_en1_mock.tracks;
}

void source_input(long long at, int to_idrive) { (void)at, (void)to_idrive; }
void source_screen(long long at) { (void)at; }
void source_call(int on) { (void)on; }

/* ---- controller and touchscreen: none; keys come through the core's own --input FIFO ---- */

void knob_start(void) {}
void knob_start_probe(void) {}
void knob_forward(int on) { (void)on; }
void knob_stop(void) {}
int knob_probe(int seconds) { (void)seconds; return -1; }
int vmost_watch(int seconds) { (void)seconds; return -1; }
void touch_start(void) {}
void touch_stop(void) {}
int touch_probe(int seconds) { (void)seconds; return -1; }
int touch_sniff(int seconds) { (void)seconds; return -1; }
