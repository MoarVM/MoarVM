#ifndef MVM_6MODEL_REPRS_UNINSTANTIABLE_H
#define MVM_6MODEL_REPRS_UNINSTANTIABLE_H

/* Representation used by Uninstantiables. */
struct MVMUninstantiable {
    MVMObject common;
};

/* Function for REPR setup. */
const MVMREPROps * MVMUninstantiable_initialize(MVMThreadContext *tc);

#endif /* MVM_6MODEL_REPRS_UNINSTANTIABLE_H */
