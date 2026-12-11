#ifndef MVM_IO_SIGNALS_H
#define MVM_IO_SIGNALS_H

MVMObject * MVM_io_get_signals(MVMThreadContext *tc);
MVMObject * MVM_io_signal_handle(MVMThreadContext *tc,
    MVMObject *setup_notify_queue, MVMObject *setup_notify_schedulee,
    MVMObject *queue, MVMObject *schedulee, MVMint64 signal, MVMObject *async_type);

#endif /* MVM_IO_SIGNALS_H */
