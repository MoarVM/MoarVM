#ifndef MVM_6MODEL_REPRS_MVMCFUNCTION_H
#define MVM_6MODEL_REPRS_MVMCFUNCTION_H

/* Representation holding a pointer to a C function, which is passed
 * MVMArgs describing the arguments that it receives. */
struct MVMCFunctionBody {
    void (*func) (MVMThreadContext *tc, MVMArgs arg_info);
};
struct MVMCFunction {
    MVMObject common;
    MVMCFunctionBody body;
};

/* Function for REPR setup. */
const MVMREPROps * MVMCFunction_initialize(MVMThreadContext *tc);

#endif /* MVM_6MODEL_REPRS_MVMCFUNCTION_H */
