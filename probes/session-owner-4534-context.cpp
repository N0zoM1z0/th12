#include "SessionOwner4534Initialization.hpp"
// External callback bodies remain diagnostic anchors; never run this image.
extern "C" SessionThreeChainOwner4534View *__stdcall SessionOwner4534Probe(SessionThreeChainOwner4534View *self,int operation)
{
    if(operation==0)return CreateSessionOwner4534();
    if(operation==1){InitializeSessionOwner4534(self);return self;}
    delete self;return 0;
}
