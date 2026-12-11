#include "AnimationVmRelatedScript.hpp"
#include "SceneAnimationVm.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

int main()
{
    // Only the reviewed draw-node and script fields are exercised. No actual
    // game allocation, constructor, callback or rendering path is involved.
    SceneAnimationVmView *vms = static_cast<SceneAnimationVmView *>(calloc(3, sizeof(SceneAnimationVmView)));
    assert(vms);
    SceneAnimationVmView *root = vms, *first = vms + 1, *second = vms + 2;
    root->scriptId = 8; first->scriptId = 12; second->scriptId = -7;
    root->drawNode.vm = root; root->drawNode.next = &first->drawNode;
    first->drawNode.vm = first; first->drawNode.next = &second->drawNode;
    second->drawNode.vm = second; second->drawNode.next = 0;
    assert(FindRelatedAnimationVmByScript(root, 8) == root);
    assert(FindRelatedAnimationVmByScript(root, 12) == first);
    assert(FindRelatedAnimationVmByScript(root, -7) == second);
    assert(!FindRelatedAnimationVmByScript(root, 65529));
    assert(!FindRelatedAnimationVmByScript(root, 9));
    assert(FindRelatedAnimationVmByScript(root, -1) == first);
    root->scriptId = -1;
    assert(FindRelatedAnimationVmByScript(root, -1) == root);
    root->scriptId = 8;
    root->drawNode.next = 0;
    assert(!FindRelatedAnimationVmByScript(root, -1));
    first->scriptId = 8;
    root->drawNode.next = &first->drawNode;
    assert(FindRelatedAnimationVmByScript(root, 8) == root);
    free(vms);
    return 0;
}
