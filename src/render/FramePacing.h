#ifndef RENDER_FRAMEPACING_H
#define RENDER_FRAMEPACING_H

#ifdef PIRATES_MODERN
// The modern build's frame pacing: vertical sync and a frame-rate limit (Config.ini's [Modern] VSync and
// FrameRateLimit, Options > Video Settings). The scenes' logic runs on the frame's time, so how many frames a second
// are drawn is the player's choice.

extern bool g_bVsync;
// Frames a second at most; 0 for no limit.
extern int g_frameRateLimit;

// The limits Video Settings offers, in order; 0 first ("Unlimited").
const int FRAME_RATE_LIMIT_CHOICES = 8;
extern const int g_frameRateLimitChoices[FRAME_RATE_LIMIT_CHOICES];

// A Config.ini value as a limit: 0 or less is none, anything else is kept within 10 .. 1000.
int ToFrameRateLimit(int value);
// "Unlimited", or the limit's number ("144"); a static buffer.
const char* GetFrameRateLimitName(int limit);

// Takes the setting and, with a renderer, resets the device with its presentation interval.
void SetVsync(bool on);

// Waits until the frame-rate limit lets the next frame be shown; called just before each frame is presented.
void LimitFrameRate();
#endif

#endif
