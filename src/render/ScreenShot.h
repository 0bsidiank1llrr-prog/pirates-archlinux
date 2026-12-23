#ifndef RENDER_SCREENSHOT_H
#define RENDER_SCREENSHOT_H

#include "core/String.h"

// The screenshot writer CityEconomy makes at start-up; after Print Screen the frame loop calls Take when screenshots
// are allowed. The destructor is not virtual (CityEconomy deletes a PiratesScreenShot through its own type).
class ScreenShot {
public:
    ScreenShot() {
        SetName("ScreenShot");
        m_dirCreated = false;
    }
    ~ScreenShot() {
    }
    // Writes the frame to the file as a 32-bit .tga; false when PrepareFrame refuses, the renderer gives no frame or
    // the file cannot be written.
    virtual bool Save(const char* path);
    // Saves the next free ".\ScreenShots\<name>NNNN.tga" (NNNN 0000 .. 9998), creating the directory the first
    // time; false when all are taken.
    virtual bool Take();
    // Called before the frame is taken; the base does nothing and returns true.
    virtual bool PrepareFrame() {
        return true;
    }

    void SetName(String name);

    String m_name;
    bool m_dirCreated;  // the ScreenShots directory was created (or tried)
};

class PiratesScreenShot : public ScreenShot {
public:
    PiratesScreenShot();
    // After Alt+Print Screen: draws the frame once more without the interface (SCREEN_DRAW_INTERFACE cleared).
    virtual bool PrepareFrame();

    bool m_bRedrawWithoutInterface;  // set by Alt+Print Screen
};

extern PiratesScreenShot* g_pScreenShot;

#endif
