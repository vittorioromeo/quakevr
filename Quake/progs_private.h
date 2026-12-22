// progs_private.h -- the VM's private state: what of qcvm_t only the VM's own files read (pr_edict.c, pr_exec.c,
// pr_cmds.c and the few beside them). Split from progs.h, which nearly every game and server file reaches: a field
// added or changed here recompiles this header's few includers, not the game. A new table or counter of the VM goes
// here unless game_rt.h's inline code or many files read it.
//
// The fields still lie inside qcvm_t (its `priv`, sized below and in progs.h): qcvm_priv->x is one load from qcvm, as
// qcvm->x was, and a VM is cleared, copied and freed as a whole, as before.
#ifndef QUAKE_PROGS_PRIVATE_H
#define QUAKE_PROGS_PRIVATE_H

#include "progs.h"

typedef struct prhashtable_s
{
    int          capacity;
    const char** strings;
    int*         indices;
} prhashtable_t;

typedef struct qcvm_private_s
{
    // was static inside pr_edict
    const char** knownstrings;
    int          maxknownstrings;
    int          numknownstrings;
    const char** firstfreeknownstring; // free list (singly linked)

    unsigned char* knownzone;
    size_t         knownzonesize;

    prhashtable_t ht_fields;
    prhashtable_t ht_functions;
    prhashtable_t ht_globals;

    // the extensions' warnings (pr_exec.c, PR_CheckBuiltinExtension)
    uint32_t      checked_ext[(QCEXT_COUNT + 31) / 32];
    uint32_t      advertised_ext[(QCEXT_COUNT + 31) / 32];
    uint32_t      warned_builtin[2][(MAX_BUILTINS + 31) / 32];
    qcextension_t builtin_ext[MAX_BUILTINS];
} qcvm_private_t;

// a VM's private state; qcvm_priv: the current one's
#define QCVM_PRIVATE(vm) ((qcvm_private_t*)(vm)->priv)
#define qcvm_priv        QCVM_PRIVATE(qcvm)

#ifdef __cplusplus
static_assert(sizeof(qcvm_private_t) <= QCVM_PRIVATE_SIZE, "raise QCVM_PRIVATE_SIZE (progs.h)");
static_assert(alignof(qcvm_private_t) <= alignof(void*), "qcvm_t's priv is aligned as a pointer");
#else
_Static_assert(sizeof(qcvm_private_t) <= QCVM_PRIVATE_SIZE, "raise QCVM_PRIVATE_SIZE (progs.h)");
_Static_assert(_Alignof(qcvm_private_t) <= _Alignof(void*), "qcvm_t's priv is aligned as a pointer");
#endif

#endif /* QUAKE_PROGS_PRIVATE_H */
