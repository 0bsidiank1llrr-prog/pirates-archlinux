// Toolchain smoke test (tools/toolchain/smoke.py): one translation unit that touches every
// dependency the game links statically or imports, so a build of it proves the headers and
// libraries resolve. Not part of the reconstruction.
#include <windows.h>
#include <d3dx9.h>
#include <NiMain.h>
#include <NiAnimation.h>
#include <NiCollision.h>
#include <NiDX9Renderer.h>
#include <mss.h>
#include <stdio.h>

int main()
{
    NiInit();
    {
        NiNodePtr spNode = new NiNode;
        spNode->SetName("smoke");
        spNode->SetTranslate(NiPoint3(1.0f, 2.0f, 3.0f));
        spNode->Update(0.0f);

        D3DXMATRIX kMat;
        D3DXMatrixRotationY(&kMat, 0.5f);

        printf("node %s world x %.1f, d3dx m11 %.4f, sizeof(NiNode) %u, sizeof(NiAVObject) %u\n",
            (const char*)spNode->GetName(), spNode->GetWorldTranslate().x, kMat._11,
            (unsigned)sizeof(NiNode), (unsigned)sizeof(NiAVObject));
    }
    NiShutdown();

    // referenced so the imports are kept, never called
    if (GetTickCount() == 0)
    {
        AIL_startup();
        NiDX9Renderer::Create(0, 0, (NiDX9Renderer::FlagType)0, 0, 0);
    }
    return 0;
}
