# OrderMatch

Simulate a single symbol with integer limit orders, price-time priority and partial fills.

Educational C++20 project. O0 passed the core and CLI tests in Debug and Release on Windows with MSVC.

## Build and test

Use CMake 3.20 or newer and a C++20 compiler. Run from this repository.

```sh
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
```

## Demo

Use `LIMIT BUY|SELL id ticks quantity`, `BOOK` and `EXIT` in uppercase. IDs, prices and quantities are positive signed 64-bit integers. TRADE prints maker ID, taker ID, price and filled quantity. BOOK prints side, ID, price and remaining quantity.

```text
LIMIT SELL 1 10100 100
LIMIT SELL 2 10100 50
LIMIT BUY 3 10200 120
BOOK
EXIT
```

PowerShell with a Visual Studio generator

```powershell
Get-Content examples/orders.txt | .\build\Debug\ordermatch_cli.exe
```

With a single-configuration generator use `build/ordermatch_cli` and redirect standard input from `examples/orders.txt`. On Windows use the .exe suffix.

Verified demo output

```text
TRADE 1 3 10100 100
TRADE 2 3 10100 20
SELL 2 10100 30
```

## Scope

Synthetic simulator only. No cancellation, market orders, network access, live trading or latency claims.

Read the [architecture](docs/ARCHITECTURE.md), [milestones](docs/ROADMAP.md) and [verification log](docs/PROGRESS.md).
