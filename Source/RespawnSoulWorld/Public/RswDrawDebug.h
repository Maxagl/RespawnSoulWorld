#pragma once

// Compile-time gate for all project DrawDebug calls.
// RSW_ENABLE_DRAW_DEBUG is supplied by RespawnSoulWorld.Build.cs.
#ifndef RSW_ENABLE_DRAW_DEBUG
#define RSW_ENABLE_DRAW_DEBUG 0
#endif

#if RSW_ENABLE_DRAW_DEBUG

// Keeps the callsite compact while compiling the DrawDebug call normally.
#define RSW_DRAW_DEBUG(...) \
	do                           \
	{                            \
		__VA_ARGS__;              \
	} while (false)

#else

// Removes both the DrawDebug call and its arguments from the compiled build.
#define RSW_DRAW_DEBUG(...)

#endif
