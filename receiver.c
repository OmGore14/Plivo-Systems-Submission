/* BASELINE RECEIVER (C) — naive on purpose. Rewrite it (C, C++, Go, or Rust).
 *
 * Ports (all 127.0.0.1):
 *   bind 47002  <- media from your sender, via the hostile relay
 *   send 47020  -> harness player. MUST be: 4-byte big-endian seq +
 *                  160-byte payload. Frame i counts only if it arrives
 *                  BEFORE its deadline t0 + DELAY_MS + i*20ms.
 *   send 47003  -> feedback to your sender, via the relay (optional)
 *
 * This baseline forwards whatever arrives straight to the player: lost
 * frames stay lost, late frames stay late, duplicates are re-sent
 * harmlessly. All yours to fix — jitter buffer, reordering, recovery.
 *
 * Env vars available: T0, DURATION_S, DELAY_MS. Harness kills the process
 * at run end; a forever-loop is fine.
 */
 #include <arpa/inet.h>
 #include <sys/socket.h>
 #include <string.h>
 #include <stdint.h>
 
 int main(void) {
     int in_fd = socket(AF_INET, SOCK_DGRAM, 0);
     struct sockaddr_in in_addr = {0};
     in_addr.sin_family = AF_INET;
     in_addr.sin_port = htons(47002);
     in_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
     bind(in_fd, (struct sockaddr *)&in_addr, sizeof in_addr);
 
     int out_fd = socket(AF_INET, SOCK_DGRAM, 0);
     struct sockaddr_in player = {0};
     player.sin_family = AF_INET;
     player.sin_port = htons(47020);
     player.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
 
     unsigned char buf[324];
     unsigned char out_buf[164];
     uint8_t seen[65536] = {0};
 
     for (;;) {
         ssize_t n = recvfrom(in_fd, buf, sizeof buf, 0, 0, 0);
         if (n <= 0) continue;
 
         uint32_t seq;
         memcpy(&seq, buf, 4);
         uint32_t host_seq = ntohl(seq);
         uint32_t idx = host_seq % 65536;
 
         if (!seen[idx]) {
             seen[idx] = 1;
             memcpy(out_buf, buf, 164);
             sendto(out_fd, out_buf, 164, 0, (struct sockaddr *)&player, sizeof player);
         }
 
         if (n == 324 && host_seq > 0) {
             uint32_t prev_seq = host_seq - 1;
             uint32_t prev_idx = prev_seq % 65536;
             if (!seen[prev_idx]) {
                 seen[prev_idx] = 1;
                 uint32_t net_prev = htonl(prev_seq);
                 memcpy(out_buf, &net_prev, 4);
                 memcpy(out_buf + 4, buf + 164, 160);
                 sendto(out_fd, out_buf, 164, 0, (struct sockaddr *)&player, sizeof player);
             }
         }
     }
     return 0;
 }
 