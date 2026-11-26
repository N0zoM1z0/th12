#include "SceneRendererConstruction.hpp"
#include "AnimationDrawing.hpp"
#include "ChainRegistration.hpp"
#include "MainRuntime.hpp"
#include <d3d9.h>
#include <string.h>

namespace
{
struct RendererChainElement : ChainElement
{
    RendererChainElement()
    {
        flags&=~1u;
        callback=0;unknown0c=0;auxiliaryCallback=0;
        priority=0;link.element=this;link.next=0;link.previous=0;
    }
};
__forceinline ChainElement *MakeRendererChain(ChainCallback callback,SceneRendererView *renderer)
{
    ChainElement *element=new RendererChainElement;
    element->flags|=3u;
    element->SetCallback(callback);
    element->context=renderer;
    return element;
}
}
SceneRendererView::SceneRendererView()
{
    // Member construction precedes this complete clear in the original owner.
    memset(this,0,sizeof(*this));
    g_AnimationTemplateQuad[0].rhw=g_AnimationTemplateQuad[1].rhw=
        g_AnimationTemplateQuad[2].rhw=g_AnimationTemplateQuad[3].rhw=1.0f;
    g_AnimationTemplateQuad[2].u=g_AnimationTemplateQuad[1].v=
        g_AnimationTemplateQuad[0].v=g_AnimationTemplateQuad[0].u=0.0f;
    g_AnimationQuad[2].u=g_AnimationQuad[1].v=g_AnimationQuad[0].v=g_AnimationQuad[0].u=0.0f;
    g_AnimationTemplateQuad[3].v=g_AnimationTemplateQuad[3].u=
        g_AnimationTemplateQuad[2].v=g_AnimationTemplateQuad[1].u=1.0f;
    g_AnimationQuad[0].rhw=g_AnimationQuad[1].rhw=g_AnimationQuad[2].rhw=g_AnimationQuad[3].rhw=1.0f;
    g_AnimationQuad[3].v=g_AnimationQuad[3].u=g_AnimationQuad[2].v=g_AnimationQuad[1].u=1.0f;
    unknown4b564c=0;texture=0;blend=0;unknown4b5641=0;mode=1;
    geometry=0;unknown4b5644=0xff;unknown4b5643=0;
    surfaces[0].key=-1;surfaces[1].key=-1;
    surfaces[2].key=-1;surfaces[3].key=-1;
    for(int i=0;i<4096;++i)pool[i].Reset();
    AddToUpdateChain(MakeRendererChain(SceneAnimationPrimaryUpdateCallback,this),27);
    AddToUpdateChain(MakeRendererChain(SceneAnimationSecondaryUpdateCallback,this),8);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer0Callback,this),4);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer1Callback,this),6);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer2Callback,this),8);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer3Callback,this),9);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer4Callback,this),11);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer5Callback,this),13);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer6Callback,this),16);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer7Callback,this),17);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer8Callback,this),18);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer9Callback,this),19);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer10Callback,this),20);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer11Callback,this),23);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer12Callback,this),25);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer13Callback,this),26);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer14Callback,this),28);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer15Callback,this),30);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer16Callback,this),34);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer17Callback,this),36);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer18Callback,this),38);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer19Callback,this),41);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer20Callback,this),42);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer23Callback,this),52);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer24Callback,this),63);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer25Callback,this),64);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer22Callback,this),51);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer21Callback,this),50);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer30Callback,this),66);
    AddToDrawChain(MakeRendererChain(SceneRendererDrawLayer31Callback,this),65);
    static_cast<IDirect3DDevice9 *>(g_MainRuntime.d3dDevice)->SetVertexShader(0);
}
