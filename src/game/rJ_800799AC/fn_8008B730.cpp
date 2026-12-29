#include "game/names.h"
/* MSL-style red-black tree: free a subtree (plain recursion, inlined into itself three levels). */
#include "game/rJ_800799AC/types.h"
#if TARGET_PC
/* Host: Wii layout (0x10-byte nodes from the game heap; m2c treeFindLowerBound reads the
   links at Wii offsets), links as 32-bit window addresses: docs/port/P3_BOOT.md 3 */
struct Node {
    FE10_P32(Node) left;
    FE10_P32(Node) right;
    u32 parent;
    u16 key;
};
#else
struct Node {
    Node* left;
    Node* right;
    u32 parent;
    u16 key;
};
#endif
struct Tree;
extern "C" {
void fn_80079210(void* p);
#pragma use_lmw_stmw on
#pragma inline_depth(3)
void treeNodeFreeSubtree(Tree* t, Node* n) {
    if (n->left) treeNodeFreeSubtree(t, n->left);
    if (n->right) treeNodeFreeSubtree(t, n->right);
    fn_80079210(n);
}
#pragma use_lmw_stmw off
}
