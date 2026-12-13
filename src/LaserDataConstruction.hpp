#pragma once
#include "SceneAnimationVm.hpp"

// Native RTTI establishes the four nominal class names and direct inheritance.
// Slot names and unreviewed storage remain physical reconstruction views.
struct LaserTweenStorageView
{
    unsigned char unknown000[0x0c];
    unsigned char unknown00c, unknown00d;
    unsigned char unknown00e[6];
    SceneVmTimer time;
    unsigned char unknown028[0xc];
};

class LaserDataInf
{
public:
    virtual void Slot00();
    virtual int Slot04(const void *);
    virtual int Slot08();
    virtual int Slot0c();
    virtual int Unlink();
    virtual int Transition(int emitItems, int respectProtection);
    virtual int Slot18(const CameraVector *, const CameraVector *, unsigned int, int);
    virtual int ApplyArea(const CameraVector *, float, unsigned int, int);
    // Only the four incoming words are currently established for this default.
    virtual int Slot20(unsigned int, unsigned int, unsigned int, unsigned int);
    virtual int Slot24(const CameraVector *, float);
    virtual int Slot28();
    virtual int Slot2c();
    virtual int Slot30();
    virtual int Slot34();
    virtual int Slot38();
    virtual int Slot3c();
    virtual int Slot40();
    virtual int Slot44();
    virtual int Slot48();
    virtual int Slot4c();
    virtual int Slot50();

    LaserDataInf *previous, *next;
    int transitionState;
    unsigned int unknown010;
    SceneVmTimer firstTime, secondTime, thirdTime;
    CameraVector position;
    unsigned char unknown05c[0xc];
    float angle;
    float length; // endpoint distance used by the line boundary test
    LaserTweenStorageView tweens[18];
    unsigned char unknown418[0x20];
    SceneVmTimer protectionTime;
    int protection;
    unsigned int unknown450;

    LaserDataInf();
};

template<int Bytes> struct LaserExtensionStorageView
{
    unsigned char bytes[Bytes];
    __forceinline LaserExtensionStorageView();
};

class LaserLineInf : public LaserDataInf
{
public:
    virtual void Slot00();
    virtual int Slot04(const void *);
    virtual int Slot08();
    virtual int Slot0c();
    virtual int Unlink();
    virtual int Transition(int, int);
    virtual int Slot18(const CameraVector *, const CameraVector *, unsigned int, int);
    virtual int ApplyArea(const CameraVector *, float, unsigned int, int);
    virtual int Slot24(const CameraVector *, float);
    virtual int Slot2c();
    virtual int Slot34();
    virtual int Slot40();

    LaserExtensionStorageView<0x1e8> extension;
    SceneAnimationVmView firstVm, secondVm;

    LaserLineInf();
};

class LaserInfiniteInf : public LaserDataInf
{
public:
    virtual void Slot00();
    virtual int Slot04(const void *);
    virtual int Slot08();
    virtual int Slot0c();
    virtual int Unlink();
    virtual int Transition(int, int);
    virtual int Slot18(const CameraVector *, const CameraVector *, unsigned int, int);
    virtual int ApplyArea(const CameraVector *, float, unsigned int, int);
    virtual int Slot24(const CameraVector *, float);

    LaserExtensionStorageView<0x208> extension;
    unsigned int unknown65c;
    SceneAnimationVmView firstVm, secondVm;

    LaserInfiniteInf();
};

struct SessionTransitionNodeView;
class LaserCurveInf : public LaserDataInf
{
public:
    virtual void Slot00();
    virtual int Slot04(const void *);
    virtual int Slot08();
    virtual int Slot0c();
    virtual int Unlink();
    virtual int Transition(int, int);
    virtual int Slot18(const CameraVector *, const CameraVector *, unsigned int, int);
    virtual int ApplyArea(const CameraVector *, float, unsigned int, int);
    virtual int Slot24(const CameraVector *, float);
    virtual int Slot2c();
    virtual int Slot30();
    virtual int Slot34();
    virtual int Slot50();

    LaserExtensionStorageView<0x1e0> extension;
    SceneAnimationVmView firstVm, secondVm;
    SessionTransitionNodeView *nodes;
    void *storagefa0;

    LaserCurveInf();
};

typedef char LaserConstructionLayout[(
    sizeof(LaserTweenStorageView) == 0x34 &&
    offsetof(LaserTweenStorageView, unknown00c) == 0x0c &&
    offsetof(LaserTweenStorageView, unknown00d) == 0x0d &&
    offsetof(LaserTweenStorageView, time) == 0x14 &&
    sizeof(LaserDataInf) == 0x454 &&
    offsetof(LaserDataInf, previous) == 4 &&
    offsetof(LaserDataInf, transitionState) == 0xc &&
    offsetof(LaserDataInf, firstTime) == 0x14 &&
    offsetof(LaserDataInf, thirdTime) == 0x3c &&
    offsetof(LaserDataInf, position) == 0x50 &&
    offsetof(LaserDataInf, angle) == 0x68 &&
    offsetof(LaserDataInf, length) == 0x6c &&
    offsetof(LaserDataInf, tweens) == 0x70 &&
    offsetof(LaserDataInf, protectionTime) == 0x438 &&
    offsetof(LaserDataInf, protection) == 0x44c &&
    sizeof(LaserLineInf) == 0xfa4 &&
    offsetof(LaserLineInf, extension) == 0x454 &&
    offsetof(LaserLineInf, firstVm) == 0x63c &&
    offsetof(LaserLineInf, secondVm) == 0xaf0 &&
    sizeof(LaserInfiniteInf) == 0xfc8 &&
    offsetof(LaserInfiniteInf, firstVm) == 0x660 &&
    offsetof(LaserInfiniteInf, secondVm) == 0xb14 &&
    sizeof(LaserCurveInf) == 0xfa4 &&
    offsetof(LaserCurveInf, firstVm) == 0x634 &&
    offsetof(LaserCurveInf, secondVm) == 0xae8 &&
    offsetof(LaserCurveInf, nodes) == 0xf9c) ? 1 : -1];
