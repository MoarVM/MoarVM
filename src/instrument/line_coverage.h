#ifndef MVM_INSTRUMENT_LINE_COVERAGE_H
#define MVM_INSTRUMENT_LINE_COVERAGE_H

void MVM_line_coverage_instrument(MVMThreadContext *tc, MVMStaticFrame *static_frame);
void MVM_line_coverage_report(MVMThreadContext *tc, MVMString *filename, MVMuint32 line_number, MVMuint16 cache_slot, char *cache);

void MVM_breakpoint_instrument(MVMThreadContext *tc, MVMStaticFrame *static_frame);

#endif /* MVM_INSTRUMENT_LINE_COVERAGE_H */
