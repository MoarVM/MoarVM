#ifndef MVM_6MODEL_REPRS_MVMDLLSYM_H
#define MVM_6MODEL_REPRS_MVMDLLSYM_H

struct MVMDLLSymBody {
    void *address;
    MVMDLLRegistry *dll;
};

struct MVMDLLSym {
    MVMObject common;
    MVMDLLSymBody body;
};

const MVMREPROps * MVMDLLSym_initialize(MVMThreadContext *tc);

#endif /* MVM_6MODEL_REPRS_MVMDLLSYM_H */
