#ifndef MVM_IO_FILEWATCHERS_H
#define MVM_IO_FILEWATCHERS_H

MVMObject * MVM_io_file_watch(MVMThreadContext *tc, MVMObject *queue,
    MVMObject *schedulee, MVMString *path, MVMObject *async_type);

#endif /* MVM_IO_FILEWATCHERS_H */
