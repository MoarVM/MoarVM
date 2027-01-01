#ifndef MVM_6MODEL_REPRS_HASHATTRSTORE_H
#define MVM_6MODEL_REPRS_HASHATTRSTORE_H

/* Representation used by HashAttrStore. */
struct MVMHashAttrStoreBody {
    MVMStrHashTable hashtable;
};
struct MVMHashAttrStore {
    MVMObject common;
    MVMHashAttrStoreBody body;
};

/* Function for REPR setup. */
const MVMREPROps * MVMHashAttrStore_initialize(MVMThreadContext *tc);

#endif /* MVM_6MODEL_REPRS_HASHATTRSTORE_H */
