#ifndef MVM_SPESH_DUMP_H
#define MVM_SPESH_DUMP_H

MVM_PUBLIC char * MVM_spesh_dump(MVMThreadContext *tc, MVMSpeshGraph *g);
MVM_PUBLIC char * MVM_spesh_dump_stats(MVMThreadContext *tc, MVMStaticFrame *sf);
MVM_PUBLIC char * MVM_spesh_dump_planned(MVMThreadContext *tc, MVMSpeshPlanned *p);
MVM_PUBLIC char * MVM_spesh_dump_arg_guard(MVMThreadContext *tc, MVMStaticFrame *sf,
        MVMSpeshArgGuard *ag);

#endif /* MVM_SPESH_DUMP_H */
