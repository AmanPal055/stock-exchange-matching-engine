# OrderMatch architecture

src/command.cpp parses exactly five fields for LIMIT. Integer conversion must consume each entire token. In src/engine.cpp submit validates positive values and rejects previously accepted IDs, even after a full fill. Rejections consume no sequence number. A monotonic sequence records arrival order.

The highest bid and lowest ask each appear first in their ordered map. Each price owns a deque. A buy crosses asks at or below its limit. A sell crosses bids at or above its limit. At each step the front maker supplies the smaller of the two remaining quantities at its own price. Subtracting this amount from both sides conserves quantity. Remove empty orders and levels. Only a positive remainder can rest.

For the demo, order 3 takes 100 from order 1, then 20 from order 2. Both asks were at 10100, so FIFO chooses order 1 first. Order 2 keeps its position with 30 left. The buy limit of 10200 caps the price.

With P levels and F fills, front removal and map erasure by iterator cost amortized O(F) across fills. Resting the remainder costs O(log(P+1)). ID checks are expected O(1). The ID set grows with accepted orders. Processing is single-threaded.

## Interview walkthrough

Trace the stopping condition. If a buy still has quantity when the lowest ask exceeds its limit, every later ask is at least as expensive. It is safe to stop and queue the remainder. Integer ticks make equality exact. FIFO comes from appending at the back and filling only the front, even when IDs arrive out of order.

## File guide

- `include/ordermatch/engine.hpp` declares the public types and operations.
- `src/engine.cpp`, `src/command.cpp` implement the library.
- `apps/ordermatch_cli.cpp` handles the demonstration and formatting.
- `examples/orders.txt` records the small demonstration input.
- `tests/core.cpp` exercises non-crossing orders, both crossing directions, multiple levels, FIFO, partial fills, duplicate IDs, malformed numbers, overflow and unchanged books.
- `tests/demo.cmake` compares the CLI with `tests/demo.out` and checks the exit code.
- `CMakeLists.txt` builds the library, CLI and tests separately. See benchmarks/ for future measurement requirements.
