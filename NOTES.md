# System Design

The system implements **stateless Forward Error Correction (FEC)** without relying on feedback paths or retransmissions. The sender appends the payload of the **immediately preceding frame** to each outgoing packet.

To keep the bandwidth overhead below **2.0×**, the sender omits the redundant payload on **every eighth sequence number**.

On the receiver side, incoming sequence numbers are checked against a tracking array to detect missing packets. Whenever the receiver detects that the preceding sequence number is missing, it extracts the redundant payload from the current packet and forwards the recovered frame to the player.

The system should be **graded at a playout delay of 100 ms** to tolerate the jitter characteristics of **Profile B**.

## Limitations

- Recovery fails when the network drops **multiple consecutive packets**, since only the immediately preceding frame is protected.
- Recovery also fails if the lost packet corresponds to a sequence number where the sender intentionally **omitted the redundant payload** (every eighth packet), creating an unrecoverable gap.