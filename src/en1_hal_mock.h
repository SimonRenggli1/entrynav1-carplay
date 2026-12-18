/* entrynav1-carplay: what the mock hardware layer saw (read by the tests).
 * SPDX-License-Identifier: GPL-3.0-only
 * Copyright (C) 2026 Simon Renggli
 */
#ifndef EN1_HAL_MOCK_H
#define EN1_HAL_MOCK_H

struct en1_mock {
    int display_open;
    unsigned display_w, display_h;
    unsigned access_units, key_frames;
    unsigned long long video_bytes;
    unsigned long long pcm_frames;
    unsigned tracks;
    int refuse_routes;   /* set by a test: the car refuses every audio route */
};
extern struct en1_mock g_en1_mock;

#endif
