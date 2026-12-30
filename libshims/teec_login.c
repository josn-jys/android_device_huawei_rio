#define _GNU_SOURCE
#include <dlfcn.h>
#include <stdint.h>

typedef uint32_t (*teec_open_session_fn)(void *ctx, void *ses,
                                         const void *uuid, uint32_t method,
                                         const void *data, void *op,
                                         uint32_t *origin);

uint32_t TEEC_OpenSession(void *ctx, void *ses, const void *uuid,
                          uint32_t method, const void *data, void *op,
                          uint32_t *origin)
{
    static teec_open_session_fn real = 0;
    if (!real) {
        void *h = dlopen("/system/vendor/lib64/libteec.so", RTLD_LAZY | RTLD_NOLOAD);
        if (!h) h = dlopen("/system/vendor/lib64/libteec.so", RTLD_LAZY);
        if (h) real = (teec_open_session_fn)dlsym(h, "TEEC_OpenSession");
        if (!real) real = (teec_open_session_fn)dlsym(RTLD_NEXT, "TEEC_OpenSession");
    }
    if (!real) { if (origin) *origin = 0; return 0xffff0001u; }
    return real(ctx, ses, uuid, 0, data, op, origin);   /* 强制 method = 0 */
}
