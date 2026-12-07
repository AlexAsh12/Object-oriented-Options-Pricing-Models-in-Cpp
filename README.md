<div align="center">

# Object-Oriented Option Pricing in C++

**Black-Scholes · Cox-Ross-Rubinstein binomial trees · Monte Carlo**

A compact C++17 library that prices European, digital, American and Asian options<br>
through a clean separation between *contracts* and *pricing models*.

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![CMake](https://img.shields.io/badge/build-CMake-064F8C?logo=cmake&logoColor=white)
![Dependencies](https://img.shields.io/badge/dependencies-none-brightgreen)
![Course](https://img.shields.io/badge/ESILV-C%2B%2B%20for%20Finance-8A2BE2)

[Features](#features) · [Results](#results) · [Architecture](#architecture) · [Models](#models) · [Project brief](#project-brief) · [Quick start](#quick-start) · [Team](#team)

</div>

---

## Features

| | Black-Scholes<br>closed form | CRR<br>binomial tree | Monte Carlo<br>(Black-Scholes) |
|---|:---:|:---:|:---:|
| European call / put | Price + delta | Tree + closed-form sum | Yes, with 95 % CI |
| European digital call / put | Price + delta | Yes | Yes |
| American call / put | — | Yes, with early-exercise map | — |
| Asian call / put (arithmetic average) | — | — | Yes, with 95 % CI |

- **Three independent methods** that cross-check each other on the same contract.
- **American options** with the full optimal early-exercise policy stored node by node.
- **CRR → Black-Scholes convergence**: a second `CRRPricer` constructor calibrates the tree from (r, σ, T).
- **Streaming Monte Carlo**: constant memory, refinable estimate, confidence interval on demand.
- **Zero dependencies**: standard library only.

## Results

Parameters: S₀ = 100, K = 100, r = 5 %, σ = 20 %, T = 1 year.

| Option | Method | Price |
|---|---|---:|
| European call | Black-Scholes closed form | **10.4506** (Δ = 0.6368) |
| European call | CRR, N = 1 000 steps | 10.4523 |
| European call | Monte Carlo, 10⁶ paths | 10.4487 · CI₉₅ [10.4198, 10.4775] |
| European put | Black-Scholes / CRR (N = 1 000) | **5.5735** / 5.5752 |
| American put | CRR, N = 1 000 steps | **6.0915** (early-exercise premium ≈ 0.52) |
| Asian call, 12 monthly fixings | Monte Carlo, 2·10⁵ paths | 6.1390 · CI₉₅ [6.1018, 6.1762] |

> [!NOTE]
> The three methods agree on vanilla options to within a few basis points, and the American put is worth more than its European counterpart, as theory predicts.
> The test suite also checks **put-call parity** in the tree and **digital call + digital put = e^(−rT)**.
> Monte Carlo figures vary slightly from run to run (the generator is seeded with `std::random_device`).

## Architecture

Options describe *what* is priced; pricers describe *how*. Any option can be handed to any compatible pricer through an `Option*`.

```mermaid
classDiagram
    direction TB
    class Option {
        <<abstract>>
        +getExpiry() double
        +payoff(double) double*
        +payoffPath(vector~double~) double
        +isAsianOption() bool
        +isAmericanOption() bool
    }
    class EuropeanVanillaOption { <<abstract>> }
    class EuropeanDigitalOption { <<abstract>> }
    class AmericanOption { <<abstract>> }
    class AsianOption {
        <<abstract>>
        +payoffPath(vector~double~) double
    }

    Option <|-- EuropeanVanillaOption
    Option <|-- EuropeanDigitalOption
    Option <|-- AmericanOption
    Option <|-- AsianOption
    EuropeanVanillaOption <|-- CallOption
    EuropeanVanillaOption <|-- PutOption
    EuropeanDigitalOption <|-- EuropeanDigitalCallOption
    EuropeanDigitalOption <|-- EuropeanDigitalPutOption
    AmericanOption <|-- AmericanCallOption
    AmericanOption <|-- AmericanPutOption
    AsianOption <|-- AsianCallOption
    AsianOption <|-- AsianPutOption

    class BlackScholesPricer {
        +operator()() double
        +delta() double
    }
    class CRRPricer {
        +compute()
        +get(n, i) double
        +getExercise(n, i) bool
        +operator()(closed_form) double
    }
    class BlackScholesMCPricer {
        +generate(nb_paths)
        +operator()() double
        +confidenceInterval() vector~double~
    }
    class BinaryTree~T~
    class MT {
        <<singleton>>
        +rand_unif()$ double
        +rand_norm()$ double
    }

    BlackScholesPricer ..> Option : prices
    CRRPricer ..> Option : prices
    BlackScholesMCPricer ..> Option : prices
    CRRPricer *-- BinaryTree~T~ : values + exercise policy
    BlackScholesMCPricer ..> MT : draws N(0,1)
```

### Design choices

| Choice | Why |
|---|---|
| **Options and pricers are separate** | The same `CallOption` goes through all three pricers, so methods are directly comparable. |
| **Polymorphism, not type switches** | Pricers only call `payoff()` / `payoffPath()`. `AsianOption::payoffPath` (marked `final`) averages the path; the default uses the terminal price. |
| **`BinaryTree<T>` template** | One recombining tree stores option values (`double`) and the exercise policy (`bool`): (N+1)(N+2)/2 nodes instead of 2^(N+1). |
| **`MT` singleton** | One `std::mt19937` for the whole program; private constructor, copy disabled. |
| **Streaming Monte Carlo** | Only Σx and Σx² are kept, so memory is O(1) and `generate()` can be called again to refine the estimate. |
| **Input validation** | Negative strikes or expiries are rejected; `CRRPricer` enforces no-arbitrage (D < R < U) and refuses Asian options. |

## Models

<details>
<summary><b>Black-Scholes closed form</b></summary>

$$C = S_0\,\Phi(d_1) - K e^{-rT}\Phi(d_2), \qquad P = K e^{-rT}\Phi(-d_2) - S_0\,\Phi(-d_1)$$

$$d_{1,2} = \frac{\ln(S_0/K) + (r \pm \tfrac{1}{2}\sigma^2)T}{\sigma\sqrt{T}}$$

Digital call: $e^{-rT}\Phi(d_2)$, digital put: $e^{-rT}\Phi(-d_2)$. Deltas are computed in closed form as well.

</details>

<details>
<summary><b>Cox-Ross-Rubinstein binomial tree</b></summary>

Stock price at node $(n, i)$ and risk-neutral probability:

$$S(n,i) = S_0 (1+U)^i (1+D)^{n-i}, \qquad q = \frac{R-D}{U-D}$$

Backward induction from $H(N,i) = h(S(N,i))$:

$$H(n,i) = \frac{q\,H(n+1,i+1) + (1-q)\,H(n+1,i)}{1+R}$$

For **American** options, each node takes $\max(\text{continuation}, h(S(n,i)))$ and the tree records whether exercising is optimal.
For European options a **closed-form sum** is also available:

$$H(0,0) = \frac{1}{(1+R)^N}\sum_{i=0}^{N}\binom{N}{i} q^i (1-q)^{N-i}\, h\big(S(N,i)\big)$$

**Black-Scholes limit**: with $h = T/N$,
$U = e^{(r+\sigma^2/2)h + \sigma\sqrt{h}} - 1$, $D = e^{(r+\sigma^2/2)h - \sigma\sqrt{h}} - 1$, $R = e^{rh} - 1$.

</details>

<details>
<summary><b>Monte Carlo under Black-Scholes</b></summary>

Paths are simulated exactly on the fixing dates $t_1 < \dots < t_m$:

$$S_{t_k} = S_{t_{k-1}} \exp\Big(\big(r - \tfrac{1}{2}\sigma^2\big)(t_k - t_{k-1}) + \sigma\sqrt{t_k - t_{k-1}}\;Z_k\Big), \quad Z_k \sim \mathcal{N}(0,1)$$

Each path gives a discounted payoff $X = e^{-rT}\,h(S_{t_1}, \dots, S_{t_m})$ (arithmetic average of the fixings for Asian options, terminal price otherwise).
The price is the sample mean $\overline{X}$, with the 95 % confidence interval $\overline{X} \pm 1.96\,\hat\sigma/\sqrt{n}$.

</details>

## Project brief

The project follows the *C++ for Finance* brief by J. Pu (ESILV, 2026), split into four parts: Black-Scholes, the CRR model, path-dependent options with Monte Carlo, and American options in the binomial model.
Two excerpts:

<table>
  <tr>
    <td width="50%" valign="top"><img src="docs/images/brief-crr-model.png" alt="Project brief, Part II: the Cox-Ross-Rubinstein model"></td>
    <td width="50%" valign="top"><img src="docs/images/brief-american-options.png" alt="Project brief, Part IV: American options in the binomial model"></td>
  </tr>
  <tr>
    <td align="center"><sub>Part II: the Cox-Ross-Rubinstein binomial model</sub></td>
    <td align="center"><sub>Part IV: American options and early exercise</sub></td>
  </tr>
</table>

## Quick start

**Requirements:** a C++17 compiler (GCC, Clang or MSVC) and optionally CMake ≥ 3.16.

```bash
git clone https://github.com/AlexAsh12/Object-oriented-Options-Pricing-Models-in-Cpp.git
cd Object-oriented-Options-Pricing-Models-in-Cpp

# With CMake
cmake -S . -B build
cmake --build build
./build/CppFinanceProject

# Or directly with g++
g++ -std=c++17 -Wall -Wextra *.cpp -o tests && ./tests
```

`test_main.cpp` runs the test functions in `CRR_Pricer.cpp`: binary-tree display, CRR prices, digital options and Black-Scholes digital prices.

### Usage

```cpp
#include "CallOption.h"
#include "AmericanPutOption.h"
#include "AsianCallOption.h"
#include "BlackScholesPricer.h"
#include "BlackScholesMCPricer.h"
#include "CRRPricer.h"

CallOption call(1.0, 100.0);                                  // expiry, strike

BlackScholesPricer bs(&call, 100.0, 0.05, 0.20);              // S0, r, sigma
double price = bs(), delta = bs.delta();

AmericanPutOption amPut(1.0, 100.0);
CRRPricer crr(&amPut, 1000, 100.0, 0.05, 0.20);               // N steps, S0, r, sigma
double amPrice   = crr();
bool exerciseNow = crr.getExercise(0, 0);

std::vector<double> fixings;                                  // 12 monthly fixings
for (int k = 1; k <= 12; ++k) fixings.push_back(k / 12.0);
AsianCallOption asian(fixings, 100.0);
BlackScholesMCPricer mc(&asian, 100.0, 0.05, 0.20);
mc.generate(200000);
double asianPrice = mc();
std::vector<double> ci = mc.confidenceInterval();             // {low, high}
```

## Project structure

```
├── Option.h/.cpp                     abstract base class
├── EuropeanVanillaOption, CallOption, PutOption
├── EuropeanDigitalOption, EuropeanDigitalCallOption, EuropeanDigitalPutOption
├── AmericanOption, AmericanCallOption, AmericanPutOption
├── AsianOption, AsianCallOption, AsianPutOption
├── BlackScholesPricer.h/.cpp         closed-form price and delta
├── BinaryTree.h                      recombining tree template
├── CRRPricer.h                       binomial pricer (European and American)
├── BlackScholesMCPricer.h/.cpp       Monte Carlo pricer
├── MT.h/.cpp                         Mersenne-Twister singleton
├── CRR_Pricer.cpp, test_main.cpp     tests
└── CMakeLists.txt
```

## Team

Team project for the *C++ for Finance* course at [ESILV](https://www.esilv.fr/) (engineering school, Paris), 2026.

| Part | Content | Author |
|---|---|---|
| I | Option hierarchy, Black-Scholes closed-form pricer | [Remi2Vini](https://github.com/Remi2Vini) |
| II | `BinaryTree<T>`, `CRRPricer`, digital options, Black-Scholes digital pricing | [AlexAsh12](https://github.com/AlexAsh12) |
| III | Asian options, `MT` singleton, Monte Carlo pricer | [wh1t3r0s3-12](https://github.com/wh1t3r0s3-12) |
| IV | American options in the CRR model | [Lokaatme](https://github.com/Lokaatme) |
| — | Integration: merging the parts, removing duplicate classes, build setup | [AlexAsh12](https://github.com/AlexAsh12) |
