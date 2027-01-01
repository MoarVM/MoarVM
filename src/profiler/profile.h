#ifndef MVM_PROFILER_PROFILE_H
#define MVM_PROFILER_PROFILE_H

void MVM_profile_start(MVMThreadContext *tc, MVMObject *config);
MVMObject * MVM_profile_end(MVMThreadContext *tc);

#endif /* MVM_PROFILER_PROFILE_H */
