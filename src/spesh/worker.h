#ifndef MVM_SPESH_WORKER_H
#define MVM_SPESH_WORKER_H

void MVM_spesh_worker_start(MVMThreadContext *tc);
void MVM_spesh_worker_stop(MVMThreadContext *tc);
void MVM_spesh_worker_join(MVMThreadContext *tc);


#endif /* MVM_SPESH_WORKER_H */
