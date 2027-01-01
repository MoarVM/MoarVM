#ifndef MVM_6MODEL_REPRS_NATIVECALL_H
#define MVM_6MODEL_REPRS_NATIVECALL_H

/* Representation for a native callsite. */
struct MVMNativeCallBody {
    char       *lib_name;
    DLLib      *lib_handle;
    char       *sym_name;
    void       *entry_point;
#ifdef HAVE_LIBFFI
    ffi_abi     convention;
    ffi_type  **ffi_arg_types;
    ffi_type   *ffi_ret_type;
#else
    MVMint16    convention;
#endif
    MVMint16    num_args;
    MVMint16    ret_type;
    MVMint16   *arg_types;
    MVMObject **arg_info;
    MVMCode    *resolve_lib_name;
    MVMObject  *resolve_lib_name_arg;
    MVMint8     variadic;
};

struct MVMNativeCall {
    MVMObject common;
    MVMNativeCallBody body;
};

/* Function for REPR setup. */
const MVMREPROps * MVMNativeCall_initialize(MVMThreadContext *tc);

#endif /* MVM_6MODEL_REPRS_NATIVECALL_H */
