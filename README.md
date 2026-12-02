# Object-Oriented Option Pricing Models in C++

A small C++17 library that prices equity options with three classical methods and a clean object-oriented design:

- **Black-Scholes closed form**: price and delta of European vanilla and digital options
- **Cox-Ross-Rubinstein (CRR) binomial tree**: European and **American** options, early-exercise policy, closed-form binomial formula, and CRR as an approximation of Black-Scholes
- **Monte Carlo** under Black-Scholes: European and path-dependent **Asian** options, with a running estimate and a 95 % confidence interval

Team project for the *C++ for Finance* course at ESILV (engineering school, Paris), 2026.

## Results

Example run with S0 = 100, K = 100, r = 5 %, σ = 20 %, T = 1 year:

| Option | Method | Price |
|---|---|---|
| European call | Black-Scholes closed form | 10.4506 (delta 0.6368) |
| European call | CRR, N = 1000 steps | 10.4523 |
| European call | Monte Carlo, 10⁶ paths | 10.4487, 95 % CI [10.4198, 10.4775] |
| European put | Black-Scholes / CRR (N = 1000) | 5.5735 / 5.5752 |
| American put | CRR, N = 1000 steps | 6.0915 (early-exercise premium ≈ 0.52) |
| Asian call (12 monthly fixings) | Monte Carlo, 2·10⁵ paths | 6.1390, 95 % CI [6.1018, 6.1762] |

The three methods agree on vanilla options, and the American put is worth more than its European counterpart, as expected.
Sanity checks in the tests include put-call parity in the binomial tree and digital call + digital put = discount factor.

## Design

```
Option (abstract: payoff, payoffPath, isAsianOption, isAmericanOption)
├── EuropeanVanillaOption (abstract) ── CallOption, PutOption
├── EuropeanDigitalOption (abstract) ── EuropeanDigitalCallOption, EuropeanDigitalPutOption
├── AsianOption (abstract)           ── AsianCallOption, AsianPutOption
└── AmericanOption (abstract)        ── AmericanCallOption, AmericanPutOption

Pricers (take an Option*):
  BlackScholesPricer      closed-form price and delta (vanilla and digital)
  CRRPricer               binomial tree, built on BinaryTree<double> and BinaryTree<bool>
  BlackScholesMCPricer    Monte Carlo, random numbers from the MT singleton
```

Key choices:

- **Options and pricers are separate.** An option only describes a contract (expiry, strike, payoff); a pricer describes a model. The same `CallOption` is priced by all three pricers, which makes the methods directly comparable.
- **Polymorphism instead of type switches.** Pricers call `payoff()` / `payoffPath()` through `Option*`; `AsianOption::payoffPath` averages the path, while the default version uses the final price only.
- **`BinaryTree<T>` template.** One recombining-tree class stores both option values (`double`) and the American early-exercise policy (`bool`); memory is (N+1)(N+2)/2 nodes instead of 2^(N+1).
- **`MT` singleton.** A single `std::mt19937` for the whole program, with copy disabled and a private constructor.
- **Streaming Monte Carlo.** No path is stored: only the running sum and sum of squares, so memory is constant and the estimate can be refined by calling `generate()` again.
- **Input validation.** Constructors reject negative strikes and expiries, and `CRRPricer` rejects arbitrage parameters (it requires D < R < U) and Asian options.

## Build and run

With CMake:

```bash
cmake -S . -B build
cmake --build build
./build/CppFinanceProject
```

Or directly with g++:

```bash
g++ -std=c++17 -Wall -Wextra *.cpp -o tests
./tests
```

`test_main.cpp` holds the `main()` and calls the test functions in `CRR_Pricer.cpp` (binary tree display, CRR prices, digital options, Black-Scholes digital prices).

## Team and contributions

Built with [Remi2Vini](https://github.com/Remi2Vini), [wh1t3r0s3-12](https://github.com/wh1t3r0s3-12) and [Lokaatme](https://github.com/Lokaatme).

- **Part I, Black-Scholes** (option hierarchy, closed-form pricer): Remi2Vini
- **Part II, CRR model** (`BinaryTree<T>`, `CRRPricer`, digital options, Black-Scholes digital pricing): AlexAsh12
- **Part III, Asian options and Monte Carlo** (`MT`, `BlackScholesMCPricer`): wh1t3r0s3-12
- **Part IV, American options in CRR**: Lokaatme
- **Integration** (merging the parts, removing duplicate classes, build setup): AlexAsh12
