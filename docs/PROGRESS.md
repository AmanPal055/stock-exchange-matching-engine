# OrderMatch progress

## 18 December 2026 — O0

Simulate a single symbol with integer limit orders, price-time priority and partial fills.

Tests passed for non-crossing orders, both crossing directions, multiple levels, FIFO, partial fills, duplicate IDs, malformed numbers, overflow and unchanged books.

### Verification

Windows x64, MSVC 19.52.37032, CMake 4.3.1 and Ninja Multi-Config. Both core and demo passed in Debug and Release (2/2 per configuration). The standalone CLI matched tests/demo.out in both builds. Run in a Visual Studio developer shell with Ninja on PATH.

```powershell
cmake -S . -B build-day1 -G "Ninja Multi-Config"
cmake --build build-day1 --config Debug
ctest --test-dir build-day1 -C Debug --output-on-failure
Get-Content examples/orders.txt | .\build-day1\Debug\ordermatch_cli.exe
```

Synthetic simulator only. No cancellation, market orders, network access, live trading or latency claims.

Next milestone O1 — Add cancellation with ID lookup and test that market order remainders never rest.

Repeat the build, test and demo commands with Release in place of Debug.

### Interview practice

- Why use integer ticks?
- Why does the maker set the price?
- When is it safe to erase a level?
