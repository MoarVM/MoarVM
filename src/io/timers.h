#ifndef MVM_IO_TIMERS_H
#define MVM_IO_TIMERS_H

MVMObject * MVM_io_timer_create(MVMThreadContext *tc, MVMObject *queue,
    MVMObject *schedulee, MVMint64 timeout, MVMint64 repeat, MVMObject *async_type);

#endif /* MVM_IO_TIMERS_H */
