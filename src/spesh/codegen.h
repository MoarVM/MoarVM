#ifndef MVM_SPESH_CODEGEN_H
#define MVM_SPESH_CODEGEN_H

/* The result produced from specializing bytecode. */
struct MVMSpeshCode {
    /* The specialized bytecode. */
    MVMuint8 *bytecode;

    /* The size of the produced bytecode. */
    MVMuint32 bytecode_size;

    /* Updated set of frame handlers. */
    MVMFrameHandler *handlers;

    /* Deopt usage info, which will be stored on the candidate. */
    MVMint32 *deopt_usage_info;

    MVMint32 *deopt_synths;
    MVMuint64 num_deopt_synths;

    MVMuint8 *annotations_data;
    MVMuint32 num_annotations;
};

MVMSpeshCode * MVM_spesh_codegen(MVMThreadContext *tc, MVMSpeshGraph *g);

#endif /* MVM_SPESH_CODEGEN_H */
