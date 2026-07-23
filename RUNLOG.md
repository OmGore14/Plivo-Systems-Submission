# Network Profile Evaluation

## Results

### Profile A (`profileA.json`)
- **Delay:** 60 ms
- **Miss Rate:** 0.47%
- **Overhead:** 1.90×
- **Status:** ✅ Valid

### Profile B (`profileB.json`)
- **Delay:** 60 ms
- **Miss Rate:** 29.07%
- **Overhead:** 1.90×
- **Status:** ❌ Invalid (due to excessive jitter)

### Profile B (`profileB.json`)
- **Delay:** 100 ms
- **Miss Rate:** 0.93%
- **Overhead:** 1.90×
- **Status:** ✅ Valid

**Observation:** Increasing the playout delay from **60 ms** to **100 ms** successfully absorbed jitter spikes, reducing the miss rate from **29.07%** to **0.93%** while keeping the overhead unchanged.

---

# Sender Architecture Changes

The sender architecture was modified from **full Forward Error Correction (FEC)** to **selective redundancy** to satisfy the scoring constraints.

### Changes Made
- Appended the historical payload on **7 out of every 8 frames** instead of every frame.
- Reduced the overall bandwidth overhead to remain **strictly below the allowed threshold**.
- Maintained robust protection against isolated packet drops while meeting the overhead requirement.