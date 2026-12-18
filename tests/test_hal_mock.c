/* entrynav1-carplay: the mock hardware layer behaves as the CarPlay core expects of a head unit.
 * SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Simon Renggli
 */
#include <assert.h>
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include "cp.h"
#include "en1_hal_mock.h"

/* the two cp_util.c functions the mock uses, without Mbed TLS */
static unsigned g_slept;
void say(const char* fmt, ...) { (void)fmt; }
void sleep_ms(unsigned ms) { g_slept += ms; }

int main(void)
{
    unsigned w = 0, h = 0;
    struct alsa_out o;
    short pcm[480] = { 0 }, mic[160];
    const unsigned char au[5] = { 0, 0, 0, 1, 0x65 };
    void* in;
    unsigned i;

    assert(!display_screen_size(&w, &h) && w == 1280 && h == 480);

    display_child_au(0, 0, au, sizeof(au), 1);   /* before open: dropped */
    assert(g_en1_mock.access_units == 0);
    assert(!display_child_open(1280, 480));
    display_child_au(au, 4, au, sizeof(au), 1);
    display_child_au(0, 0, au, sizeof(au), 0);
    assert(g_en1_mock.access_units == 2 && g_en1_mock.key_frames == 1 && g_en1_mock.video_bytes == 14);
    display_child_close();
    assert(!g_en1_mock.display_open);

    assert(!alsa_load());
    alsa_out_init(&o, "entertainment", 48000, 2);
    assert(!alsa_out_open(&o) && o.pcm && o.opens == 1);
    assert(!alsa_out_write(&o, pcm, 240) && !alsa_out_write(&o, pcm, 240));
    assert(o.frames == 480 && g_en1_mock.pcm_frames == 480);
    assert(g_slept == 10);   /* 480 frames at 48 kHz: the output paces the core */
    alsa_out_close(&o);
    assert(!o.pcm);

    in = alsa_in_open("mic1", 16000, 1);
    assert(in);
    for (i = 0; i < 160; ++i)
        mic[i] = 1234;
    assert(alsa_in_read(in, mic, 160) == 160 && mic[0] == 0 && mic[159] == 0);
    in = alsa_in_open("mic1", 16000, 2);   /* stereo: both channels of every frame zeroed */
    mic[159] = 1234;
    assert(alsa_in_read(in, mic, 80) == 80 && mic[159] == 0);
    alsa_in_close(in);

    assert(!car_audio_start());
    assert(!source_held(0) && !source_refused(0));
    source_want(0, 1);
    assert(source_held(0) && !source_held(1) && !source_taken(0));
    g_en1_mock.refuse_routes = 1;   /* as the EntryNav2 car that refused Siri's route */
    source_want(1, 1);
    assert(!source_held(1) && source_refused(1) && source_refused(0));
    source_want(7, 1);              /* no such route */
    assert(!source_held(7) && !source_refused(7));
    car_audio_stop();
    assert(!source_refused(0));

    assert(mean_square_db(0) == -99);
    assert(fabs(mean_square_db(1.0)) < 1e-9);
    assert(fabs(mean_square_db(0.25) + 6.0206) < 1e-3);

    puts("test_hal_mock: ok");
    return 0;
}
