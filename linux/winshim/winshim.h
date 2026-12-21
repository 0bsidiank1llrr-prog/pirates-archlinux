// Shared by the files of linux/winshim: the Win32 calls the game and the engine make, on SDL3 and POSIX.
#pragma once
#include <windows.h>

#include <string>
#include <vector>

// A path as the game writes it (backslashes, any letter case, maybe "Z:") -> the file on disk.
std::string UnixPath(const char* windowsPath);
// A path on disk -> as the game expects one: "Z:\home\...".
std::string WindowsPath(const std::string& unixPath);
// The names in a directory that match a pattern as FindFirstFile and _findfirst take one ("Saves\*.sav"), and the
// directory on disk. False when the directory cannot be read.
bool FindFiles(const char* windowsPattern, std::string* directory, std::vector<std::string>* names);

// A 16-bit character as Windows-1252 narrows it (the code page the game's 8-bit text is in): Latin-1 as it is, U+2019
// and the rest of 0x80-0x9F's punctuation to their bytes, anything else '?'.
char WideToWindows1252(unsigned int c);
// The reverse: a Windows-1252 byte as the 16-bit character it stands for.
unsigned int Windows1252ToWide(unsigned char c);
