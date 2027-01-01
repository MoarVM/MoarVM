#ifndef MVM_SPESH_DEOPT_H
#define MVM_SPESH_DEOPT_H

void MVM_spesh_deopt_all(MVMThreadContext *tc);
void MVM_spesh_deopt_one(MVMThreadContext *tc, MVMuint32 deopt_idx);
MVMint32 MVM_spesh_deopt_find_inactive_frame_deopt_idx(MVMThreadContext *tc,
        MVMFrame *frame, MVMSpeshCandidate *spesh_cand);
void MVM_spesh_deopt_during_unwind(MVMThreadContext *tc);
MVM_STATIC_INLINE MVMuint32 MVM_spesh_deopt_bytecode_pos(MVMuint32 deopt) {
    return deopt >> 1;
}
MVM_STATIC_INLINE MVMuint32 MVM_spesh_deopt_is_pre(MVMuint32 deopt) {
    return deopt & 1;
}

#endif /* MVM_SPESH_DEOPT_H */
