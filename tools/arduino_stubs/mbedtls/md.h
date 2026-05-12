#ifndef MBEDTLS_MD_H_STUB
#define MBEDTLS_MD_H_STUB

/* Minimal stub of mbedtls/md.h to satisfy editor diagnostics. */
#include <stddef.h>

typedef struct mbedtls_md_info_t {
    int dummy;
} mbedtls_md_info_t;

typedef struct mbedtls_md_context_t {
    void* ctx_data;
} mbedtls_md_context_t;

#define MBEDTLS_MD_SHA256 1

const mbedtls_md_info_t* mbedtls_md_info_from_type(int md_type);
void mbedtls_md_init(mbedtls_md_context_t* ctx);
int mbedtls_md_setup(mbedtls_md_context_t* ctx, const mbedtls_md_info_t* info, int hmac);
int mbedtls_md_starts(mbedtls_md_context_t* ctx);
int mbedtls_md_update(mbedtls_md_context_t* ctx, const unsigned char* input, size_t ilen);
int mbedtls_md_finish(mbedtls_md_context_t* ctx, unsigned char* output);
void mbedtls_md_free(mbedtls_md_context_t* ctx);

#endif /* MBEDTLS_MD_H_STUB */
