# Project Specification: High-Performance NASDAQ ITCH 5.0 Feed Handler

## 1. Project Goal
Build a low-latency market data feed handler in C++20 that parses NASDAQ TotalView-ITCH 5.0 messages and updates a local Limit Order Book.

## 2. Technical Constraints (Strict)
* **Language:** C++23 (Must use standard features over OS-specific ones where possible).
* **Endianness:** Use `std::byteswap` (from `<bit>`) for all byte swapping.
* **Logging:** Use `std::print` (from `<print>`) for startup/shutdown logs.
* **Memory Management:** NO dynamic allocation (`new`, `malloc`) on the "Hot Path".
* **IO:** Use `mmap` to read the PCAP/Binary file.

## 3. Architecture
1.  **MarketDataUtils:** Endianness swapping, 128-bit fixed-point price conversion.
2.  **ITCHMsgStructs:** POD (Plain Old Data) structs mirroring the ITCH 5.0 spec exactly.
3.  **MmapReader:** A wrapper around `mmap` to load the file into a `const char*` buffer.
4.  **ITCHParser:** A zero-copy parser that casts pointers from the `MmapReader` buffer to `ITCHMsgStructs`.
5.  **OrderBook:** A simplified book using flat maps or pre-allocated vectors to store orders.

## 4. Performance Targets
* Throughput: > 5 million messages/second on a single core.
* Latency: < 500ns per message dispatch.

## 5. Reference
* Protocol: NASDAQ TotalView-ITCH 5.0 Specification.
