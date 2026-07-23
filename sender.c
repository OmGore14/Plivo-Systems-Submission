/* BASELINE SENDER (C) — naive on purpose. Rewrite it (C, C++, Go, or Rust).
 *
 * Ports (all 127.0.0.1):
 *   bind 47010  <- harness source delivers frame i here at t0 + i*20ms
 *                  (format: 4-byte big-endian seq + 160-byte payload)
 *   send 47001  -> relay uplink toward the receiver (YOUR wire format)
 *   bind 47004  <- feedback from your receiver, via the relay (optional)
 *
 * This baseline forwards each frame once, unchanged, and ignores feedback.
 * No redundancy, no retransmission. It cannot pass. That is the point.
 *
 * Env vars available if you want them: T0 (epoch seconds, float),
 * DURATION_S, DELAY_MS. The harness kills this process when the run ends,
 * so a forever-loop is fine.
 *
 * build: make        run: python3 run.py --delay_ms 60
 */
 #include <arpa/inet.h>
 #include <sys/socket.h>
 #include <string.h>
 #include <stdint.h>
 
 int main(void) {
     int in_fd = socket(AF_INET, SOCK_DGRAM, 0);
     struct sockaddr_in in_addr = {0};
     in_addr.sin_family = AF_INET;
     in_addr.sin_port = htons(47010);
     in_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
     bind(in_fd, (struct sockaddr *)&in_addr, sizeof in_addr);
 
     int out_fd = socket(AF_INET, SOCK_DGRAM, 0);
     struct sockaddr_in relay = {0};
     relay.sin_family = AF_INET;
     relay.sin_port = htons(47001);
     relay.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
 
     unsigned char in_buf[164];
     unsigned char out_buf[324];
     unsigned char prev[160] = {0};
 
     for (;;) {
         ssize_t n = recvfrom(in_fd, in_buf, sizeof in_buf, 0, 0, 0);
         if (n <= 0) continue;
 
         uint32_t seq;
         memcpy(&seq, in_buf, 4);
         uint32_t host_seq = ntohl(seq);
 
         memcpy(out_buf, in_buf, 164);
         
         if (host_seq % 8 != 0) {
             memcpy(out_buf + 164, prev, 160);
             sendto(out_fd, out_buf, 324, 0, (struct sockaddr *)&relay, sizeof relay);
         } else {
             sendto(out_fd, out_buf, 164, 0, (struct sockaddr *)&relay, sizeof relay);
         }
         memcpy(prev, in_buf + 4, 160);
     }
     return 0;
 }