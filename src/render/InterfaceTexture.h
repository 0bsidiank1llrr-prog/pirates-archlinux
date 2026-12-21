#ifndef RENDER_INTERFACETEXTURE_H
#define RENDER_INTERFACETEXTURE_H

class NiPixelData;
class NiTexture;

// The interface's textures by name. "SNAP" (and any name starting with it), "SNAPALL" and "SNAPWITHMENUS" are the
// scene drawn into a 1024 x 1024 texture: SNAPALL with the screen id's capture bits set, the other SNAP names with the
// menus' bits cleared, SNAPWITHMENUS as it is. "SHOT" is the last frame scaled to 1024 x 1024 (512 x 512 below a
// 1024 wide window). A .pcx or .tga file is cut at (x, y) to *width x *height (0: the rest of the image) and padded
// to powers of two; a .dds file is the whole texture. *width and *height (0 x 0: not known yet) receive the size
// when they are 0 and, for the snapshots, x and y are 0 too. Anything else is NULL.
NiTexture* LoadInterfaceTexture(const char* name, int x, int y, int* width, int* height);

// The parts, for LoadInterfaceTexture.
bool DecodePcx(const unsigned char* data, int size);
bool LoadPcx(const char* path);
NiTexture* CreatePcxTexture(const char* path, int x, int y, int* width, int* height);
NiTexture* CreateTgaTexture(const char* path, int x, int y, int* width, int* height);
NiTexture* CreateSnapshotTexture(int width, int height);
NiTexture* CreateScreenShotTexture(NiPixelData* shot, int width, int height);

#endif
