// SPDX-License-Identifier: BSD-2-Clause-Patent
// Portable C11 timeout policy for sm8750-wifi-supplicant's 802.1X socket wait:
// block indefinitely (-1) unless waiting for four-way handshake message 1,
// avoiding 1 Hz idle wakeups while associated/authorized or disconnected.
#ifndef SM8750_WIFI_HANDSHAKE_TIMEOUT_H
#define SM8750_WIFI_HANDSHAKE_TIMEOUT_H

#include <stdint.h>

// Preserves the 10 s four-way handshake M1 timeout from sm8750-wifi-supplicant.c:15
// (IEEE 802.11-2020 section 12.7; LEAVE reason 15 = 4WAY_HANDSHAKE_TIMEOUT).
enum { SM8750_WIFI_M1_TIMEOUT_MS = 10000 };

// Compute the poll(2) timeout in milliseconds for the 802.1X control socket:
//   -1: no M1 timeout armed (hs_state != 0 or armed_since_ms <= 0); block indefinitely.
//    0: M1 wait deadline reached (elapsed >= SM8750_WIFI_M1_TIMEOUT_MS); caller should LEAVE.
//   >0: remaining milliseconds until the M1 deadline.
static inline int supplicant_m1_wait_ms(int hs_state, int64_t armed_since_ms, int64_t now_ms)
{
  if (hs_state != 0 || armed_since_ms <= 0) return -1;
  if (now_ms <= armed_since_ms) return SM8750_WIFI_M1_TIMEOUT_MS;
  int64_t elapsed = now_ms - armed_since_ms;
  if (elapsed >= SM8750_WIFI_M1_TIMEOUT_MS) return 0;
  return (int)(SM8750_WIFI_M1_TIMEOUT_MS - elapsed);
}

#endif /* SM8750_WIFI_HANDSHAKE_TIMEOUT_H */
