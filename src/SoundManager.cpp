#include "SoundManager.h"

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <mmsystem.h>
#endif

void SoundManager::play(const std::string& soundFile)
{
#ifdef _WIN32
    PlaySoundA(soundFile.c_str(), NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);
#else
    (void)soundFile;
#endif
}
