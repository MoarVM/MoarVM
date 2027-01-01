#ifndef MVM_PLATFORM_STDINT_H
#define MVM_PLATFORM_STDINT_H

#if defined(_MSC_VER) && (_MSC_VER < 1800)
#include <msinttypes/stdint.h>
#else
#include <stdint.h>
#endif

#endif /* MVM_PLATFORM_STDINT_H */
