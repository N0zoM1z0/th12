#include "replay-menu-state-fixture.hpp"

int main()
{
    _set_abort_behavior(0,_CALL_REPORTFAULT);
    Idle(0,30);Idle(19,30);Idle(27,30);Idle(0xffffffffu,30);
    Idle(20,9);Idle(21,9);Idle(23,9);Idle(24,9);Idle(25,9);Idle(26,11);Idle(20,30);
    Entry20(false);Entry20(true);
    Entry21(1,600);Entry21(1,655);Entry21(1,700);Entry21(2,-100,true);Entry21(1,600,false,1);Entry21(1,600,false,-1);
    Entry21(0,0);Entry21(0,1);Entry21(0,1,true);
    Confirm22(0);Confirm22(1);Confirm22(2);Confirm22(3);Confirm22(4);Confirm22(-1);
    Confirm22(0,1,true);Confirm22(1,3);Confirm22(1,1,false,3);Confirm22(0,3);Confirm22(2,3);
    Cancel22(3,0);Cancel22(3,1);Cancel22(0,1);Cancel22(-2,1);
    Setup(22,0);g_InputState.pressed=0x10;Snapshot();E().first.position.previous=0;E().first.position.current=2;Run();assert(count==2);Op(0,'E',41,9);Op(1,'S',10);
    Setup(22,0);g_InputState.pressed=0x10;g_InputState.repeat=0x20;Snapshot();E().first.position.previous=0;Run();assert(!count);
    NameEntry(false,false,false);NameEntry(true,false,true);NameEntry(true,true,true);NameEntry(false,true,false,0);NameEntry(false,false,false,-2);
    CancelSlots(0);CancelSlots(3);CancelSlots(0,true);
    for(int mode=24;mode<=25;++mode)
    {
        Grid(mode,0,0x40,0,12);Grid(mode,12,0x80,0,0);Grid(mode,0,0x10,0,78);Grid(mode,78,0,0x20,0);Grid(mode,13,0xc0,0,13);
        Character(mode,0,0,1);Character(mode,1,7,1);Character(mode,2,8,1);Character(mode,88,0,1);Character(mode,88,7,1);Character(mode,88,8,1);
        Character(mode,89,3,3);Character(mode,89,0,3);Character(mode,0,0,3);Character(mode,0,0,2);Character(mode,0,3,2);Character(mode,91,0,1);
    }
    Grid(25,0,0x10,0,0,true);Save(false);Save(true);ScoreName(3,true);ScoreName(3,true,true,true);ScoreName(-1,false);BlockedConfirm();
    for(int i=-1;i<4;++i){Exit(i,6);Exit(i,8);}
    Exit(2,7);Exit(2,-1);Exit(2,(-2147483647-1));Exit(2,2147483647);Exit(2,0,0x2000);
    Exit(0,8,0x2000);Exit(1,8,0x2000);Exit(2,8,0x2000);Exit(3,8,0,true);Exit(3,0,0,true,2);
    EventThrow(20,2);EventThrow(21,3);EventThrow(22,6);
    Release();printf("Replay final state-handler protocols passed (%d cases)\n",cases);return 0;
}
