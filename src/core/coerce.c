#include "moar.h"
#include "zmij-c.h"

#include "ffc.h"

MVMint64 MVM_coerce_istrue_s(MVMThreadContext *tc, MVMString *str) {
    return str == NULL || !IS_CONCRETE(str) || MVM_string_graphs_nocheck(tc, str) == 0 ? 0 : 1;
}

char work[zmij_int64_buffer_size];  /* Big enough for all unsigned also. */

MVMString * MVM_coerce_i_s(MVMThreadContext *tc, MVMint64 i) {
    /* See if we can hit the cache. */
    const int cache = 0 <= i && i < MVM_INT_TO_STR_CACHE_SIZE;
    if (cache) {
        MVMString *cached = tc->instance->int_to_str_cache[i];
        if (cached)
            return cached;
    }
    /* Otherwise, need to do the work; cache it if in range. */
    MVMString *result;
    if (i > -10000000 && i < 100000000) {
        result = (MVMString *)MVM_repr_alloc_init(tc, tc->instance->VMString);
        result->body.storage_type = MVM_STRING_IN_SITU_8;
        const int len = zmij_write_int(work, sizeof(work), i) - work;
        memcpy(result->body.storage.in_situ_8, work, 8);
        result->body.num_graphs = len;
    }
    else {
        const int len = zmij_write_llong(work, sizeof(work), i) - work;
        char *buffer = MVM_malloc(len);
        memcpy(buffer, work, len);
        result = MVM_string_ascii_from_buf_nocheck(tc, (MVMGrapheme8 *)buffer, len);
    }
    if (cache)
        tc->instance->int_to_str_cache[i] = result;
    return result;
}

MVMString * MVM_coerce_u_s(MVMThreadContext *tc, MVMuint64 i) {
    /* See if we can hit the cache. */
    const int cache = i < MVM_INT_TO_STR_CACHE_SIZE;
    if (cache) {
        MVMString *cached = tc->instance->int_to_str_cache[i];
        if (cached)
            return cached;
    }
    /* Otherwise, need to do the work; cache it if in range. */
    MVMString *result;
    if (i < 100000000) {
        result = (MVMString *)MVM_repr_alloc_init(tc, tc->instance->VMString);
        result->body.storage_type = MVM_STRING_IN_SITU_8;
        const int len = zmij_write_uint(work, sizeof(work), i) - work;
        memcpy(result->body.storage.in_situ_8, work, 8);
        result->body.num_graphs = len;
    }
    else {
        const int len = zmij_write_ullong(work, sizeof(work), i) - work;
        char *buffer = MVM_malloc(len);
        memcpy(buffer, work, len);
        result = MVM_string_ascii_from_buf_nocheck(tc, (MVMGrapheme8 *)buffer, len);
    }
    if (cache)
        tc->instance->int_to_str_cache[i] = result;
    return result;
}

MVMString * MVM_coerce_n_s(MVMThreadContext *tc, MVMnum64 n) {
    if (MVM_UNLIKELY(MVM_num_isnanorinf(tc, n))) {
        if (n == MVM_num_posinf(tc)) {
            return MVM_string_ascii_decode_nt(tc, tc->instance->VMString, "Inf");
        }
        else if (n == MVM_num_neginf(tc)) {
            return MVM_string_ascii_decode_nt(tc, tc->instance->VMString, "-Inf");
        }
        else {
            return MVM_string_ascii_decode_nt(tc, tc->instance->VMString, "NaN");
        }
    }

    char *buf = MVM_malloc(zmij_double_buffer_size);
    const size_t len = zmij_write(buf, zmij_double_buffer_size, n) - buf;
    return MVM_string_ascii_from_buf_nocheck(tc, (MVMGrapheme8 *)buf, len);
}

MVMint64 MVM_coerce_s_i(MVMThreadContext *tc, MVMString *str) {
    MVMStringIndex strgraphs = MVM_string_graphs(tc, str);
    MVMint64       result = 0;
    MVMint32       any = 0, negative = 0;

    MVMint64 cutoff;
    MVMint32 cutlim;

    if (!strgraphs)
        return result;

/*-
 * Copyright (c) 1990 The Regents of the University of California.
 * All rights reserved.
 *
 * copied from https://github.com/gcc-mirror/gcc/blob/0c0f453c4af4880c522c8472c33eef42bee9eda1/libiberty/strtoll.c
 * with minor modifications to simplify and work in MoarVM
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. [rescinded 22 July 1999]
 * 4. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */
    MVMuint16 storage_type = str->body.storage_type;
    if (storage_type == MVM_STRING_GRAPHEME_ASCII || storage_type == MVM_STRING_GRAPHEME_8 || storage_type == MVM_STRING_IN_SITU_8) {
        ffc_outcome outcome;
        result = ffc_parse_i64_simple(strgraphs, storage_type == MVM_STRING_IN_SITU_8 ? (char *)str->body.storage.in_situ_8 : str->body.storage.any_ptr, 10, &outcome);

        /* If the parse succeeded and used all the chars we take the result, otherwise we'll just fall into
         * the slow path that does more error checking/reporting.
         */
        if (outcome == FFC_OUTCOME_OK)
            return result;
    }

    MVMCodepointIter ci;
    MVM_string_ci_init(tc, &ci, str, 0, 0);
    MVMCodepoint ord;

    do {
        ord = MVM_string_ci_get_codepoint(tc, &ci);
    } while ((ord == ' ' || (ord >= '\t' && ord <= '\r')) && MVM_string_ci_has_more(tc, &ci));

    if (ord == '-') {
        negative = 1;
        if (!MVM_string_ci_has_more(tc, &ci))
            return 0;
        ord = MVM_string_ci_get_codepoint(tc, &ci);
    }
    else if (ord == '+') {
        if (!MVM_string_ci_has_more(tc, &ci))
            return 0;
        ord = MVM_string_ci_get_codepoint(tc, &ci);
    }

    cutoff = negative ? -(unsigned long long)LLONG_MIN : LLONG_MAX;
    cutlim = cutoff % (unsigned long long)10;
    cutoff /= (unsigned long long)10;

    while (1) {
        if (ord >= '0' && ord <= '9')
            ord -= '0';
        else
            break;

        if (any < 0 || result > cutoff || (result == cutoff && ord > cutlim))
            any = -1;
        else {
            any = 1;
            result *= 10;
            result += ord;
        }
        if (!MVM_string_ci_has_more(tc, &ci))
            break;
        ord = MVM_string_ci_get_codepoint(tc, &ci);
    };

    if (any < 0)
        result = negative ? LLONG_MIN : LLONG_MAX;
    else if (negative)
        result = -result;

    return result;
}

MVMuint64 MVM_coerce_s_u(MVMThreadContext *tc, MVMString *str) {
    MVMStringIndex strgraphs = MVM_string_graphs(tc, str);
    MVMuint64      result = 0;
    MVMint32       any = 0, negative = 0;

    MVMuint64 cutoff;
    MVMint32 cutlim;

    if (!strgraphs)
        return result;

/*-
 * Copyright (c) 1990 The Regents of the University of California.
 * All rights reserved.
 *
 * copied from https://github.com/gcc-mirror/gcc/blob/0c0f453c4af4880c522c8472c33eef42bee9eda1/libiberty/strtoull.c
 * with minor modifications to simplify and work in MoarVM
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in the
 *    documentation and/or other materials provided with the distribution.
 * 3. [rescinded 22 July 1999]
 * 4. Neither the name of the University nor the names of its contributors
 *    may be used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE REGENTS AND CONTRIBUTORS ``AS IS'' AND
 * ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
 * IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
 * ARE DISCLAIMED.  IN NO EVENT SHALL THE REGENTS OR CONTRIBUTORS BE LIABLE
 * FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL
 * DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS
 * OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION)
 * HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY
 * OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF
 * SUCH DAMAGE.
 */
    MVMuint16 storage_type = str->body.storage_type;
    if (storage_type == MVM_STRING_GRAPHEME_ASCII || storage_type == MVM_STRING_GRAPHEME_8 || storage_type == MVM_STRING_IN_SITU_8) {
        ffc_outcome outcome;
        result = ffc_parse_u64_simple(strgraphs, storage_type == MVM_STRING_IN_SITU_8 ? (char *)str->body.storage.in_situ_8 : str->body.storage.any_ptr, 10, &outcome);

        /* If the parse succeeded and used all the chars we take the result, otherwise we'll just fall into
         * the slow path that does more error checking/reporting.
         */
        if (outcome == FFC_OUTCOME_OK)
            return result;
    }

    MVMCodepointIter ci;
    MVM_string_ci_init(tc, &ci, str, 0, 0);
    MVMCodepoint ord;

    do {
        ord = MVM_string_ci_get_codepoint(tc, &ci);
    } while ((ord == ' ' || (ord >= '\t' && ord <= '\r')) && MVM_string_ci_has_more(tc, &ci));

    if (ord == '-') {
        negative = 1;
        if (!MVM_string_ci_has_more(tc, &ci))
            return 0;
        ord = MVM_string_ci_get_codepoint(tc, &ci);
    }
    else if (ord == '+') {
        if (!MVM_string_ci_has_more(tc, &ci))
            return 0;
        ord = MVM_string_ci_get_codepoint(tc, &ci);
    }

    cutoff = (unsigned long long)LLONG_MAX;
    cutlim = cutoff % (unsigned long long)10;
    cutoff /= (unsigned long long)10;

    while (1) {
        if (ord >= '0' && ord <= '9')
            ord -= '0';
        else
            break;

        if (any < 0 || result > cutoff || (result == cutoff && ord > cutlim))
            any = -1;
        else {
            any = 1;
            result *= 10;
            result += ord;
        }
        if (!MVM_string_ci_has_more(tc, &ci))
            break;
        ord = MVM_string_ci_get_codepoint(tc, &ci);
    };

    if (any < 0)
        result = negative ? LLONG_MIN : LLONG_MAX;
    else if (negative)
        result = -result;

    if (negative) {
        MVM_exception_throw_adhoc(tc, "Cannot coerce negative number from string to native unsigned integer");
    }

    return result;
}

MVMint64 MVM_coerce_simple_intify(MVMThreadContext *tc, MVMObject *obj) {
    /* Handle null and non-concrete case. */
    if (MVM_is_null(tc, obj) || !IS_CONCRETE(obj)) {
        return 0;
    }

    /* Otherwise, guess something appropriate. */
    else {
        const MVMStorageSpec *ss = REPR(obj)->get_storage_spec(tc, STABLE(obj));
        if (ss->can_box & MVM_STORAGE_SPEC_CAN_BOX_INT)
            return REPR(obj)->box_funcs.get_int(tc, STABLE(obj), obj, OBJECT_BODY(obj));
        else if (ss->can_box & MVM_STORAGE_SPEC_CAN_BOX_NUM)
            return (MVMint64)REPR(obj)->box_funcs.get_num(tc, STABLE(obj), obj, OBJECT_BODY(obj));
        else if (ss->can_box & MVM_STORAGE_SPEC_CAN_BOX_STR)
            return MVM_coerce_s_i(tc, REPR(obj)->box_funcs.get_str(tc, STABLE(obj), obj, OBJECT_BODY(obj)));
        else if (REPR(obj)->ID == MVM_REPR_ID_VMArray)
            return REPR(obj)->elems(tc, STABLE(obj), obj, OBJECT_BODY(obj));
        else if (REPR(obj)->ID == MVM_REPR_ID_MVMHash)
            return REPR(obj)->elems(tc, STABLE(obj), obj, OBJECT_BODY(obj));
        else
            MVM_exception_throw_adhoc(tc, "Cannot intify this object of type %s (%s)", REPR(obj)->name, MVM_6model_get_stable_debug_name(tc, STABLE(obj)));
    }
}

MVMObject * MVM_radix(MVMThreadContext *tc, MVMint64 radix, MVMString *str, MVMint64 offset, MVMint64 flag) {
    MVMObject *result;
    MVMint64 zvalue = 0;
    MVMint64 chars  = MVM_string_graphs(tc, str);
    MVMint64 value  = zvalue;
    MVMuint32 chars_converted = 0;
    MVMuint32 chars_really_converted = chars_converted;
    MVMint64   pos  = -1;
    MVMuint16  neg  = 0;
    MVMint64   ch;

    if (radix > 36) {
        MVM_exception_throw_adhoc(tc, "Cannot convert radix of %"PRId64" (max 36)", radix);
    }

    ch = (offset < chars) ? MVM_string_get_grapheme_at_nocheck(tc, str, offset) : 0;
    if ((flag & 0x02) && (ch == '+' || ch == '-' || ch == 0x2212)) {  /* MINUS SIGN */
        neg = (ch == '-' || ch == 0x2212);
        offset++;
        ch = (offset < chars) ? MVM_string_get_grapheme_at_nocheck(tc, str, offset) : 0;
    }

    while (offset < chars) {
        if (ch >= '0' && ch <= '9') ch = ch - '0'; /* fast-path for ASCII 0..9 */
        else if (ch >= 'a' && ch <= 'z') ch = ch - 'a' + 10;
        else if (ch >= 'A' && ch <= 'Z') ch = ch - 'A' + 10;
        else if (ch >= 0xFF21 && ch <= 0xFF3A) ch = ch - 0xFF21 + 10; /* uppercase fullwidth */
        else if (ch >= 0xFF41 && ch <= 0xFF5A) ch = ch - 0xFF41 + 10; /* lowercase fullwidth */
        else if (ch > 0 && MVM_unicode_codepoint_get_property_int(tc, ch, MVM_UNICODE_PROPERTY_NUMERIC_TYPE)
         == MVM_UNICODE_PVALUE_Numeric_Type_DECIMAL) {
            /* as of Unicode 9.0.0, characters with the 'de' Numeric Type (and are
             * thus also of General Category Nd, since 4.0.0) are contiguous
             * sequences of 10 chars whose Numeric Values ascend from 0 through 9.
             */

            /* the string returned for NUMERIC_VALUE_NUMERATOR contains an integer
             * value. We can use numerator because they all are from 0-9 and have
             * denominator of 1 */
            ch = fast_atoi(MVM_unicode_codepoint_get_property_cstr(tc, ch, MVM_UNICODE_PROPERTY_NUMERIC_VALUE_NUMERATOR));
        }
        else break;
        if (ch >= radix) break;
        zvalue = zvalue * radix + ch;
        offset++; pos = offset;
        chars_converted++;
        if (ch != 0 || !(flag & 0x04)) { value=zvalue; chars_really_converted = chars_converted; }
        if (offset >= chars) break;
        ch = MVM_string_get_grapheme_at_nocheck(tc, str, offset);
        if (ch != '_') continue;
        offset++;
        if (offset >= chars) break;
        ch = MVM_string_get_grapheme_at_nocheck(tc, str, offset);
    }

    if (neg || flag & 0x01) { value = -value; }

    /* initialize the object */
    result = MVM_repr_alloc_init(tc, MVM_hll_current(tc)->slurpy_array_type);
    MVMROOT(tc, result) {
        MVMObject *box_type = MVM_hll_current(tc)->int_box_type;
        MVMROOT(tc, box_type) {
            MVMObject *boxed = MVM_repr_box_int(tc, box_type, value);
            MVM_repr_push_o(tc, result, boxed);
            boxed = MVM_repr_box_int(tc, box_type, chars_really_converted);
            MVM_repr_push_o(tc, result, boxed);
            boxed = MVM_repr_box_int(tc, box_type, pos);
            MVM_repr_push_o(tc, result, boxed);
        }
    }

    return result;
}
