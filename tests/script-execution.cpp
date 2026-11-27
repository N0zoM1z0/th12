// Actual installed SCPT -> interpreter -> frame/thread/scheduler protocols.
#include "SecondaryProgramExtension.hpp"
#include "SecondaryScriptInterpreter.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

namespace
{
const unsigned int bodyBase=0x100,bodyStride=0x200;
enum ScriptIndex {Anon,Child,Control,Failure,Main,Missing,Spawn,Stop,Worker};
const char *names[]={"Anon","Child","Control","Failure","Main","Missing","Spawn","Stop","Worker"};
struct Stream
{
    unsigned char *base;unsigned int used;
    explicit Stream(unsigned char *body):base(body),used(16){}
    SecondaryInstruction *Add(int opcode,int words=0,int references=0,int time=0)
    {
        unsigned int size=sizeof(SecondaryInstruction)+words*4;assert(used+size<=bodyStride);
        SecondaryInstruction *out=reinterpret_cast<SecondaryInstruction *>(base+used);
        memset(out,0,size);out->opcode=static_cast<short>(opcode);out->bytes=static_cast<unsigned short>(size);
        out->references=static_cast<unsigned short>(references);out->arguments=static_cast<unsigned char>(words);
        out->difficulty=0xff;out->time=time;used+=size;return out;
    }
    SecondaryInstruction *Call(int opcode,const char *name,int id=0,bool parameter=false)
    {
        SecondaryInstruction *out=Add(opcode,parameter?7:(opcode==16?6:5),parameter?2:0);
        out->arguments=static_cast<unsigned char>(parameter || opcode==16?2:1);
        unsigned char *p=reinterpret_cast<unsigned char *>(out+1);
        *reinterpret_cast<int *>(p)=16;assert(strlen(name)<16);strcpy(reinterpret_cast<char *>(p+4),name);
        if(parameter){p[20]='f';p[21]='i';*reinterpret_cast<float *>(p+24)=-1.0f;}
        else if(opcode==16)*reinterpret_cast<int *>(p+20)=id;
        return out;
    }
};
SecondaryValue *Args(SecondaryInstruction *instruction)
{return reinterpret_cast<SecondaryValue *>(instruction+1);}
void Int(Stream &stream,int opcode,int value,int references=0)
{Args(stream.Add(opcode,1,references))[0].integer=value;}
void Real(Stream &stream,int opcode,float value,int references=0)
{Args(stream.Add(opcode,1,references))[0].real=value;}
void Initialize(SecondaryManager &manager,SecondaryProgramWithExtensions *program,const char *name)
{
    manager.main.flags=0x80;ResetSecondaryMainThread(&manager);manager.main.difficulty=0x5a;
    assert(manager.Initialize(program,name)==0 && manager.main.instruction && manager.current==&manager.main);
    assert(manager.main.stack.top==0 && manager.main.stack.frame==0);
}
void Nested(SecondaryProgramWithExtensions *program)
{
    SecondaryManager manager;Initialize(manager,program,"Main");
    SecondaryInstruction *start=manager.main.instruction;
    SecondaryInstruction *call=reinterpret_cast<SecondaryInstruction *>(reinterpret_cast<unsigned char *>(start)+40);
    assert(call->opcode==11 && call->references==2);
    assert(UpdateSecondaryScripts(&manager,0.5f)==0);
    assert(manager.current==&manager.main && manager.main.time==0.5f && manager.main.instruction->time==100);
    SecondaryStack &stack=manager.main.stack;
    assert(stack.frame==0 && stack.top==44);
    // Same-VM argument evaluation popped a typed float: savedTop=44 but the
    // restored TH12 snapshot is 36. Child local result/math remain observable.
    assert(*reinterpret_cast<int *>(stack.data+44)==36);
    assert(*reinterpret_cast<float *>(stack.data+48)==0);
    assert(*reinterpret_cast<SecondaryInstruction **>(stack.data+52)==call);
    assert(*reinterpret_cast<int *>(stack.data+56)==12 && *reinterpret_cast<float *>(stack.data+60)==3.0f);
    int marker=0;assert(PopSecondaryValue(&stack,'i',&marker)==0 && marker==99 && stack.top==36);
}
void Threads(SecondaryProgramWithExtensions *program)
{
    SecondaryManager manager;Initialize(manager,program,"Spawn");
    assert(UpdateSecondaryScripts(&manager,0.5f)==0);
    SecondaryThread *head=manager.threads.next;assert(head);SecondaryThread *tail=head->next;
    assert(tail && !tail->next && head->previous==&manager.threads && tail->previous==head);
    assert(head->vm->id==66 && tail->vm->id==55 && head->vm->time==0 && tail->vm->time==0);
    assert(head->vm->difficulty==0x5a && tail->vm->difficulty==0x5a);
    assert(head->vm->owner==&manager && tail->vm->owner==&manager && head->vm->stack.top==16);
    assert(*reinterpret_cast<int *>(head->vm->stack.data)==0 && *reinterpret_cast<int *>(head->vm->stack.data+4)==4);
    assert(!*reinterpret_cast<unsigned int *>(head->vm->stack.data+8) && !*reinterpret_cast<unsigned int *>(head->vm->stack.data+12));
    assert(UpdateSecondaryScripts(&manager,0.5f)==0 && manager.current==&manager.main);
    assert(head->vm->time==0.5f && tail->vm->time==0.5f && head->vm->stack.frame==16 && tail->vm->stack.frame==16);
    assert(*reinterpret_cast<int *>(head->vm->stack.data+16)==37 && *reinterpret_cast<int *>(tail->vm->stack.data+16)==37);
    head->vm->flags=0x40;tail->vm->flags=0x80;
    assert(manager.Select(program,"Control")==0 && UpdateSecondaryScripts(&manager,0.5f)==0);
    assert(manager.threads.next==tail && tail->previous==&manager.threads && !tail->next);
    assert(tail->vm->flags==0x80 && tail->vm->unknown1018==9 && tail->vm->time==1.0f && manager.current==&manager.main);
    for(int i=0;i<5;++i)assert(UpdateSecondaryScripts(&manager,0.5f)==0);
    assert(!manager.threads.next && manager.current==&manager.main);
}
void Stops(SecondaryProgramWithExtensions *program)
{
    SecondaryManager manager;Initialize(manager,program,"Spawn");
    assert(UpdateSecondaryScripts(&manager,0.5f)==0 && manager.threads.next && manager.threads.next->next);
    assert(manager.Select(program,"Stop")==0 && UpdateSecondaryScripts(&manager,0.5f)==0);
    assert(!manager.threads.next && manager.current==&manager.main);
}
void Anonymous(SecondaryProgramWithExtensions *program)
{
    SecondaryManager manager;Initialize(manager,program,"Anon");
    assert(UpdateSecondaryScripts(&manager,0.5f)==0 && manager.threads.next && manager.threads.next->vm->id==-1);
    // Lookup includes the embedded root before auxiliary nodes. Both IDs are
    // -1 here, so ID lookup finds main rather than the anonymous worker.
    assert(FindSecondaryThread(&manager,-1)==&manager.threads);
    assert(manager.Select(program,"Stop")==0 && UpdateSecondaryScripts(&manager,0.5f)==0 && !manager.threads.next);
}
void Failures(SecondaryProgramWithExtensions *program)
{
    {
        SecondaryManager manager;Initialize(manager,program,"Failure");
        assert(UpdateSecondaryScripts(&manager,0.5f)==-1 && !manager.main.instruction && manager.threads.next);
        assert(manager.current==&manager.main && manager.threads.next->vm->id==55 && manager.threads.next->vm->time==0);
        // Actual native callers release then reset: release alone retains root
        // links, while reset alone would lose the live auxiliary allocation.
        ReleaseSecondaryAuxiliaryThreads(&manager);ResetSecondaryMainThread(&manager);
        assert(!manager.threads.next && manager.current==&manager.main);
    }
    {
        SecondaryManager manager;Initialize(manager,program,"Missing");
        assert(UpdateSecondaryScripts(&manager,0.5f)==-1 && !manager.main.instruction && manager.main.stack.top==16);
        assert(manager.current==&manager.main && !manager.threads.next);
    }
    {
        SecondaryManager manager;Initialize(manager,program,"Missing");SecondaryVm destination;
        destination.owner=&manager;destination.difficulty=manager.main.difficulty;destination.id=77;
        SecondaryInstruction *first=manager.main.instruction;
        manager.main.instruction=reinterpret_cast<SecondaryInstruction *>(reinterpret_cast<unsigned char *>(first)+first->bytes);
        assert(manager.main.instruction->opcode==11);
        assert(EnterSecondaryScriptFrame(&destination,&manager.main,0)==-1);
        assert(manager.current==&destination && !manager.main.instruction && !destination.instruction && destination.stack.top==16);
        ResetSecondaryMainThread(&manager);
    }
}
}

unsigned int BuildInstalledScriptExecutionInput(unsigned char *out,unsigned int capacity)
{
    const unsigned int count=sizeof(names)/sizeof(names[0]),size=bodyBase+count*bodyStride;
    assert(size<=capacity);memset(out,0,size);*reinterpret_cast<unsigned int *>(out)=0x54504353;
    *reinterpret_cast<unsigned short *>(out+4)=1;*reinterpret_cast<unsigned short *>(out+0x10)=static_cast<unsigned short>(count);
    unsigned int *offsets=reinterpret_cast<unsigned int *>(out+0x24);char *name=reinterpret_cast<char *>(offsets+count);
    for(unsigned int i=0;i<count;++i)
    {offsets[i]=bodyBase+i*bodyStride;strcpy(name,names[i]);name+=strlen(name)+1;}
    assert(reinterpret_cast<unsigned char *>(name)<out+bodyBase);
    Stream anon(out+offsets[Anon]);Int(anon,40,0);anon.Call(15,"Worker");anon.Add(0,0,0,100);
    Stream child(out+offsets[Child]);Int(child,40,8);Int(child,42,0,1);Int(child,42,5);child.Add(50);Int(child,43,0,1);
    Real(child,44,9);child.Add(88);Real(child,45,4,1);child.Add(10);
    Stream control(out+offsets[Control]);Int(control,18,55);
    SecondaryValue *set=Args(control.Add(20,2));set[0].integer=55;set[1].integer=9;
    Int(control,19,55);Int(control,17,66);control.Add(0,0,0,100);
    Stream failure(out+offsets[Failure]);failure.Call(16,"Worker",55);failure.Add(1);
    Stream main(out+offsets[Main]);Int(main,40,32);Real(main,44,7.75f);main.Call(11,"Child",0,true);Int(main,42,99);
    SecondaryInstruction *trace=main.Add(30,9);trace->arguments=3;unsigned char *p=reinterpret_cast<unsigned char *>(trace+1);
    *reinterpret_cast<int *>(p)=16;strcpy(reinterpret_cast<char *>(p+4),"%f/%d/%%");
    p[20]='g';p[21]='f';*reinterpret_cast<float *>(p+24)=2.5f;p[28]=p[29]='i';*reinterpret_cast<int *>(p+32)=7;
    main.Add(0,0,0,100);
    Stream missing(out+offsets[Missing]);Int(missing,40,0);missing.Call(11,"Absent");
    Stream spawn(out+offsets[Spawn]);Int(spawn,40,0);spawn.Call(16,"Worker",55);spawn.Call(16,"Worker",66);spawn.Add(0,0,0,100);
    Stream stop(out+offsets[Stop]);stop.Add(21);stop.Add(0,0,0,100);
    Stream worker(out+offsets[Worker]);Int(worker,40,4);Int(worker,42,37);Int(worker,43,0,1);worker.Add(0,0,0,2);worker.Add(10,0,0,3);
    return size;
}
void RunInstalledScriptExecution()
{
    SecondaryProgramWithExtensions *program=new SecondaryProgramWithExtensions;
    assert(program->LoadFile("execution.ecl")==0 && program->fileCount==1 && program->subroutineCount==9);
    Nested(program);Threads(program);Stops(program);Anonymous(program);Failures(program);
    void *blob=program->files[0];delete program;free(blob);
}
