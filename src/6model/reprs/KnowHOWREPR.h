#ifndef MVM_6MODEL_REPRS_KNOWHOWREPR_H
#define MVM_6MODEL_REPRS_KNOWHOWREPR_H

/* Representation used for bootstrapping the KnowHOW type. */
struct MVMKnowHOWREPRBody {
    /* Methods table; a hash. */
    MVMObject *methods;

    /* Array of attribute meta-objects. */
    MVMObject *attributes;

    /* Name of the type. */
    MVMString *name;
};
struct MVMKnowHOWREPR {
    MVMObject common;
    MVMKnowHOWREPRBody body;
};

/* Function for REPR setup. */
const MVMREPROps * MVMKnowHOWREPR_initialize(MVMThreadContext *tc);

#endif /* MVM_6MODEL_REPRS_KNOWHOWREPR_H */
