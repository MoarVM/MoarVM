#ifndef MVM_6MODEL_REPRS_CPOINTER_H
#define MVM_6MODEL_REPRS_CPOINTER_H

/* Representation for C Pointer. */
struct MVMCPointerBody {
    void *ptr;
};

struct MVMCPointer {
    MVMObject common;
    MVMCPointerBody body;
};

/* Initializes the CPointer REPR. */
const MVMREPROps * MVMCPointer_initialize(MVMThreadContext *tc);

#endif /* MVM_6MODEL_REPRS_CPOINTER_H */
