#ifndef MVM_6MODEL_REPRS_MVMTRACKED_H
#define MVM_6MODEL_REPRS_MVMTRACKED_H

/* A Tracked wraps a value (obj/str/int/num) such that we can . */
struct MVMTrackedBody {
    MVMRegister value;
    MVMCallsiteFlags kind;
};
struct MVMTracked {
    MVMObject common;
    MVMTrackedBody body;
};

/* Function for REPR setup. */
const MVMREPROps * MVMTracked_initialize(MVMThreadContext *tc);

/* Operations for creating MVMTracked objects. */
MVMObject * MVM_tracked_create(MVMThreadContext *tc, MVMRegister value, MVMCallsiteFlags kind);

#endif /* MVM_6MODEL_REPRS_MVMTRACKED_H */
