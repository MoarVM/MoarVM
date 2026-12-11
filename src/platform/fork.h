#ifndef MVM_PLATFORM_FORK_H
#define MVM_PLATFORM_FORK_H

MVMint64 MVM_platform_supports_fork(MVMThreadContext *tc);
MVMint64 MVM_platform_fork(MVMThreadContext *tc);

#endif /* MVM_PLATFORM_FORK_H */
