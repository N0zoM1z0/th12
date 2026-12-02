#include "AsciiTextQueue.hpp"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    _set_printf_count_output(1);
    unsigned char *storage=static_cast<unsigned char *>(malloc(sizeof(AsciiSceneView)+32));
    assert(storage);memset(storage,0xa5,sizeof(AsciiSceneView)+32);
    AsciiSceneView *scene=reinterpret_cast<AsciiSceneView *>(storage+16);
    AsciiTextQueueFields *queue=reinterpret_cast<AsciiTextQueueFields *>(scene);
    queue->count=0;scene->selectedIndex=0x12345678;
    scene->scaleX=1.5f;scene->scaleY=-2.5f;scene->unknown18f8c=0x98765432;
    unsigned int values[]={11,12,13,14};memcpy(scene->unknown18f94,values,sizeof(values));
    scene->mode=15;scene->alignment=16;
    unsigned int bits[]={0x80000000,0x7fc12345,0x3f800000};
    CameraVector position;memcpy(&position,bits,sizeof(position));
    scene->QueueSmallTextFormat(&position,"%d %s %.2f",-27,"bytes",1.25);
    AsciiQueuedText &first=queue->requests[0];
    assert(queue->count==1 && !strcmp(first.text,"-27 bytes 1.25"));
    assert(!memcmp(&first.position,&position,sizeof(position)));
    assert(first.font==1 && first.value124==11 && first.value128==13 && first.value12c==14);
    assert(first.color==0x12345678 && first.flags==0x98765432);
    assert(first.scaleX==1.5f && first.scaleY==-2.5f && first.mode==15 && first.alignment==16);
    assert(first.untouched118==0xa5a5a5a5 && static_cast<unsigned char>(first.text[16])==0xa5);

    // Formatting changes the live count before the actual queue chooses a slot.
    queue->count=0;
    scene->QueueSmallTextFormat(&position,"abc%n",&queue->count);
    assert(queue->count==4 && !strcmp(queue->requests[3].text,"abc"));
    assert(queue->requests[3].font==1 && queue->requests[2].font==0xa5a5a5a5);

    // The final stamp overrides the option copied by QueueText, after %n.
    int *fontOption=reinterpret_cast<int *>(scene->unknown18f94)+1;
    scene->QueueSmallTextFormat(&position,"long%n",fontOption);
    assert(*fontOption==4 && queue->requests[4].font==1);
    scene->QueueSmallTextFormat(&position,"");
    assert(queue->count==6 && !queue->requests[5].text[0] && queue->requests[5].font==1);

    char last[256];memset(last,'q',255);last[255]=0;queue->count=319;
    scene->QueueSmallTextFormat(&position,"%s",last);
    assert(queue->count==320 && !memcmp(queue->requests[319].text,last,sizeof(last)));
    assert(queue->requests[319].font==1 && queue->requests[319].untouched118==0xa5a5a5a5);

    // A rejected queue operation still stamps the previous final slot and
    // performs real CRT formatting side effects. Everything else is preserved.
    queue->requests[319].font=91;
    unsigned char *snapshot=static_cast<unsigned char *>(malloc(sizeof(AsciiSceneView)));
    assert(snapshot);memcpy(snapshot,scene,sizeof(AsciiSceneView));
    scene->QueueSmallTextFormat(&position,"full%n",&scene->selectedIndex);
    reinterpret_cast<AsciiSceneView *>(snapshot)->selectedIndex=4;
    reinterpret_cast<AsciiTextQueueFields *>(snapshot)->requests[319].font=1;
    assert(queue->count==320 && !memcmp(snapshot,scene,sizeof(AsciiSceneView)));
    for(int i=0;i<16;++i)
        assert(storage[i]==0xa5 && storage[16+sizeof(AsciiSceneView)+i]==0xa5);
    free(snapshot);free(storage);
    puts("ASCII small-text mixed-varargs/option/count/capacity protocols passed");
    return 0;
}
