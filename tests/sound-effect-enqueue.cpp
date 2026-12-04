#include "SoundEffectEnqueue.hpp"
#include <assert.h>
#include <string.h>

SoundManagerQueueView g_SoundManagerQueue;
SoundEffectEnqueueDescriptorView g_SoundEffectEnqueueDescriptors[60];

namespace
{
SoundEffectRuntimeView *Effects()
{
    return reinterpret_cast<SoundEffectRuntimeView *>(g_SoundManagerQueue.unknown1988);
}
void Reset()
{
    memset(&g_SoundManagerQueue,0,sizeof(g_SoundManagerQueue));
    memset(g_SoundEffectEnqueueDescriptors,0,sizeof(g_SoundEffectEnqueueDescriptors));
    for(int i=0;i<12;++i)
    {
        g_SoundManagerQueue.effects.ids[i]=-1;
        for(int j=0;j<128;++j)g_SoundManagerQueue.effects.pans[i][j]=0x12345678;
    }
    for(int i=0;i<61;++i)
    {
        Effects()[i].unknown004=0xabcdef01;Effects()[i].pan=321;Effects()[i].wasPlaying=99;
    }
    g_SoundEffectEnqueueDescriptors[2].enqueueValue=-317;
}
// Real stdcall COM layout; only the two methods used by stop-all can succeed.
struct Buffer : SoundBufferView
{
    int gets,stops;DWORD status;
    SoundEffectRuntimeView *replaceRecord;SoundBufferView *replacement;
    Buffer():gets(0),stops(0),status(0),replaceRecord(0),replacement(0){}
    HRESULT WINAPI GetStatus(DWORD *output)
    {
        ++gets;*output=status;
        if(replaceRecord)replaceRecord->buffer=replacement;
        return E_FAIL; // Native ignores HRESULT and consumes the written status.
    }
    HRESULT WINAPI Stop(){++stops;return E_FAIL;}
    HRESULT WINAPI QueryInterface(const GUID &,void **){assert(false);return E_FAIL;}
    ULONG WINAPI AddRef(){assert(false);return 0;}
    ULONG WINAPI Release(){assert(false);return 0;}
    HRESULT WINAPI GetCaps(SoundBufferCapabilities *){assert(false);return E_FAIL;}
    HRESULT WINAPI GetCurrentPosition(DWORD *,DWORD *){assert(false);return E_FAIL;}
    HRESULT WINAPI GetFormat(SoundWaveFormatView *,DWORD,DWORD *){assert(false);return E_FAIL;}
    HRESULT WINAPI GetVolume(LONG *){assert(false);return E_FAIL;}
    HRESULT WINAPI GetPan(LONG *){assert(false);return E_FAIL;}
    HRESULT WINAPI GetFrequency(DWORD *){assert(false);return E_FAIL;}
    HRESULT WINAPI Initialize(SoundDeviceView *,const SoundBufferDescription *){assert(false);return E_FAIL;}
    HRESULT WINAPI Lock(DWORD,DWORD,void **,DWORD *,void **,DWORD *,DWORD){assert(false);return E_FAIL;}
    HRESULT WINAPI Play(DWORD,DWORD,DWORD){assert(false);return E_FAIL;}
    HRESULT WINAPI SetCurrentPosition(DWORD){assert(false);return E_FAIL;}
    HRESULT WINAPI SetFormat(const SoundWaveFormatView *){assert(false);return E_FAIL;}
    HRESULT WINAPI SetVolume(LONG){assert(false);return E_FAIL;}
    HRESULT WINAPI SetPan(LONG){assert(false);return E_FAIL;}
    HRESULT WINAPI SetFrequency(DWORD){assert(false);return E_FAIL;}
    HRESULT WINAPI Unlock(void *,DWORD,void *,DWORD){assert(false);return E_FAIL;}
    HRESULT WINAPI Restore(){assert(false);return E_FAIL;}
};
}
int main()
{
    Reset();QueueMenuSound(0x15,2);
    QueueMenuSound(0x25,2);
    assert(g_SoundManagerQueue.effects.ids[0]==2 && g_SoundManagerQueue.effects.counts[0]==2);
    assert(!g_SoundManagerQueue.effects.pans[0][0] && !g_SoundManagerQueue.effects.pans[0][1]);
    Reset();QueueMenuSound(2);
    assert(!g_SoundManagerQueue.enabled); // No enable/volume gate in the producer.
    assert(g_SoundManagerQueue.effects.ids[0]==2 && g_SoundManagerQueue.effects.counts[0]==1);
    assert(!g_SoundManagerQueue.effects.pans[0][0] && g_SoundManagerQueue.effects.pans[0][1]==0x12345678);
    assert(Effects()[2].unknown004==static_cast<unsigned int>(-317) && Effects()[2].pan==321);
    assert(Effects()[1].unknown004==0xabcdef01 && Effects()[3].unknown004==0xabcdef01);
    Effects()[2].unknown004=777;QueueMenuSound(2);
    assert(g_SoundManagerQueue.effects.counts[0]==2 && Effects()[2].unknown004==777 && !g_SoundManagerQueue.effects.pans[0][1]);
    QueuePositionedSound(2,192.0f);assert(g_SoundManagerQueue.effects.counts[0]==3 && g_SoundManagerQueue.effects.pans[0][2]==1000 && Effects()[2].unknown004==777);
    QueuePositionedSound(2,-192.0f);assert(g_SoundManagerQueue.effects.pans[0][3]==-1000);
    QueuePositionedSound(2,384.0f);assert(g_SoundManagerQueue.effects.pans[0][4]==2000);
    QueuePositionedSound(2,0.576f);assert(g_SoundManagerQueue.effects.pans[0][5]==2);
    QueuePositionedSound(2,-0.576f);assert(g_SoundManagerQueue.effects.pans[0][6]==-2);
    QueuePositionedSound(2,-0.0f);assert(g_SoundManagerQueue.effects.pans[0][7]==0);
    // An intermediate float product would instead yield3/-3 for0.576f.
    volatile float rounded=0.576f*1000.0f;assert(static_cast<int>(rounded/192.0)==3);
    g_SoundManagerQueue.effects.counts[0]=127;QueuePositionedSound(2,96.0f);
    assert(g_SoundManagerQueue.effects.counts[0]==128 && g_SoundManagerQueue.effects.pans[0][127]==500);
    SoundEffectQueue fullRow=g_SoundManagerQueue.effects;QueueMenuSound(2);QueuePositionedSound(2,-96.0f);
    assert(memcmp(&fullRow,&g_SoundManagerQueue.effects,sizeof(fullRow))==0);
    Reset();g_SoundManagerQueue.effects.counts[0]=7;QueueMenuSound(2);
    assert(g_SoundManagerQueue.effects.counts[0]==8 && !g_SoundManagerQueue.effects.pans[0][0] && g_SoundManagerQueue.effects.pans[0][7]==0x12345678);
    Reset();g_SoundManagerQueue.effects.ids[0]=1;g_SoundManagerQueue.effects.ids[2]=2;
    QueueMenuSound(2);assert(g_SoundManagerQueue.effects.ids[1]==2 && g_SoundManagerQueue.effects.counts[1]==1 && g_SoundManagerQueue.effects.counts[2]==0);
    Reset();QueuePositionedSound(2,96.0f);
    assert(g_SoundManagerQueue.effects.ids[0]==2 && g_SoundManagerQueue.effects.counts[0]==1 && g_SoundManagerQueue.effects.pans[0][0]==500);
    assert(Effects()[2].unknown004==static_cast<unsigned int>(-317) && Effects()[2].pan==321);
    Reset();for(int i=0;i<12;++i)g_SoundManagerQueue.effects.ids[i]=i;
    fullRow=g_SoundManagerQueue.effects;QueueMenuSound(20);QueuePositionedSound(20,64.0f);
    assert(memcmp(&fullRow,&g_SoundManagerQueue.effects,sizeof(fullRow))==0 && Effects()[20].unknown004==0xabcdef01);
    QueueMenuSound(11);assert(g_SoundManagerQueue.effects.counts[11]==1); // Last slot is reachable.
    Reset();Buffer pending;Effects()[2].buffer=&pending;RequestSoundEffectStop(2);
    assert(!pending.gets && !pending.stops && Effects()[2].wasPlaying==99);
    assert(g_SoundManagerQueue.effects.ids[0]==2 && g_SoundManagerQueue.effects.counts[0]==-1 && g_SoundManagerQueue.effects.pans[0][0]==0x12345678 && Effects()[2].unknown004==0xabcdef01);
    g_SoundManagerQueue.effects.counts[0]=12;RequestSoundEffectStop(2);assert(g_SoundManagerQueue.effects.counts[0]==-1);
    Reset();for(int i=0;i<12;++i)g_SoundManagerQueue.effects.ids[i]=i;
    fullRow=g_SoundManagerQueue.effects;RequestSoundEffectStop(20);assert(memcmp(&fullRow,&g_SoundManagerQueue.effects,sizeof(fullRow))==0);
    RequestSoundEffectStop(11);assert(g_SoundManagerQueue.effects.counts[11]==-1);
    // Native's upper-bound-only append accepts a queued stop count of-1.
    // This Windows/i386 example observes the previous row's final pan cell;
    // it is not a portable C++ indexing guarantee or a new safety policy.
    Reset();g_SoundManagerQueue.effects.ids[0]=1;g_SoundManagerQueue.effects.ids[1]=2;
    RequestSoundEffectStop(2);QueuePositionedSound(2,96.0f);
    assert(g_SoundManagerQueue.effects.counts[1]==0 && g_SoundManagerQueue.effects.pans[0][127]==500);
    Reset();Buffer first,last,replacement;first.status=0xa5;last.status=2;
    Effects()[0].buffer=&first;Effects()[59].buffer=&last;
    first.replaceRecord=&Effects()[0];first.replacement=&replacement;
    g_SoundManagerQueue.effects.ids[0]=2;g_SoundManagerQueue.effects.counts[0]=4;
    fullRow=g_SoundManagerQueue.effects;RequestSoundEffectStop(-7);
    assert(memcmp(&fullRow,&g_SoundManagerQueue.effects,sizeof(fullRow))==0);
    assert(first.gets==1 && !first.stops && replacement.stops==1 && last.gets==1 && last.stops==1);
    assert(Effects()[0].wasPlaying==1 && Effects()[59].wasPlaying==0 && Effects()[1].wasPlaying==0 && Effects()[60].wasPlaying==99);
    assert(Effects()[0].pan==321 && Effects()[0].unknown004==0xabcdef01);
    // All-stop retains pending requests and does not prevent later appends.
    QueueMenuSound(2);assert(g_SoundManagerQueue.effects.counts[0]==5);
    return 0;
}
