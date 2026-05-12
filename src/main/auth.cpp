#include "auth.h"
#include "mbedtls/md.h"
#include <Arduino.h>
#include <string.h>

// SHA-256 of "1234"
// To change PIN: compute SHA-256 of your new PIN at
// https://emn178.github.io/online-tools/sha256.html
static const char STORED_HASH[] =
  "03ac674216f3e15c761ee1a5e255f067953623c8b388b4459e13f978d7c846f4";

static void compute_sha256(const char* input, char* output_hex) {
  byte hash[32];
  mbedtls_md_context_t ctx;
  const mbedtls_md_info_t* info = mbedtls_md_info_from_type(MBEDTLS_MD_SHA256);

  mbedtls_md_init(&ctx);
  mbedtls_md_setup(&ctx, info, 0);
  mbedtls_md_starts(&ctx);
  mbedtls_md_update(&ctx, (const unsigned char*)input, strlen(input));
  mbedtls_md_finish(&ctx, hash);
  mbedtls_md_free(&ctx);

  for (int i = 0; i < 32; i++) {
    sprintf(output_hex + (i * 2), "%02x", hash[i]);
  }
  output_hex[64] = '\0';
}

void auth_init() {
  Serial.println("[AUTH] Auth module ready.");
}

bool auth_check_pin(const char* input) {
  char computed[65];
  compute_sha256(input, computed);
  bool match = (strcmp(computed, STORED_HASH) == 0);
  Serial.print("[AUTH] PIN check: ");
  Serial.println(match ? "MATCH" : "FAIL");
  return match;
}