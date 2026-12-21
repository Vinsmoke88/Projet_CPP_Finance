# C++ for Finance - Project 2026

## Contents

The project contains only `.cpp` and `.h` files, and no `main()` function: it is a set of classes to be used from a `main()` file written by the user.

| Part | Classes |
|------|---------|
| Part I | `Option`, `EuropeanVanillaOption`, `CallOption`, `PutOption`, `BlackScholesPricer` |
| Part II | `BinaryTree`, `CRRPricer`, `EuropeanDigitalOption`, `EuropeanDigitalCallOption`, `EuropeanDigitalPutOption` |
| Part III | `AsianOption`, `AsianCallOption`, `AsianPutOption`, `MT`, `BlackScholesMCPricer` |
| Part IV | `AmericanOption`, `AmericanCallOption`, `AmericanPutOption` |
| Tests | `Tests.cpp` |

## Requirements

A C++17 compatible `g++` compiler.

## 1. Compile the project

Go to the folder containing all the files. Every `.cpp` file is compiled into an object file:

```bash
g++ -std=c++17 -Wall -c *.cpp
```

## 2. Run the project with your own main()

Write a file with a `main()` in the same folder, for example `example_main.cpp`:

```cpp
#include <iostream>
#include "CallOption.h"
#include "AsianCallOption.h"
#include "BlackScholesPricer.h"
#include "BlackScholesMCPricer.h"
#include "CRRPricer.h"

int main()
{
    CallOption call(1.0, 100.0);

    BlackScholesPricer bs(&call, 100.0, 0.05, 0.2);
    std::cout << "Black-Scholes : " << bs() << std::endl;

    CRRPricer crr(&call, 500, 100.0, 0.05, 0.2);
    std::cout << "CRR           : " << crr() << std::endl;

    BlackScholesMCPricer mc(&call, 100.0, 0.05, 0.2);
    mc.generate(100000);
    std::cout << "Monte Carlo   : " << mc() << std::endl;

    AsianCallOption asian({0.25, 0.5, 0.75, 1.0}, 100.0);
    BlackScholesMCPricer mcAsian(&asian, 100.0, 0.05, 0.2);
    mcAsian.generate(100000);
    std::cout << "Asian (MC)    : " << mcAsian() << std::endl;
    return 0;
}
```

Compile it together with the project and run it.

Linux / macOS / Git Bash:

```bash
g++ -std=c++17 -I. example_main.cpp $(ls *.cpp | grep -v Tests.cpp | grep -v example_main.cpp) -o example
./example
```

Windows:

```powershell
g++ -std=c++17 -I. example_main.cpp (Get-ChildItem *.cpp | Where-Object { $_.Name -ne 'Tests.cpp' -and $_.Name -ne 'example_main.cpp' }).Name -o example
.\example.exe
```

Expected output (the Monte Carlo values vary slightly from one run to another):

```
Black-Scholes : 10.4506
CRR           : 10.4489
Monte Carlo   : about 10.45
Asian (MC)    : about 6.9
```

If you use another file with its own `main()`, put it in the folder and compile everything:

```bash
g++ -std=c++17 -I. *.cpp -o run
```

Only one `main()` must be present among the compiled files.

## 3. Run the tests

`Tests.cpp` does not contain a `main()`: the command below provides one on the fly, so no file with a `main()` is needed. The folder must not contain any other `main()`.

Linux / macOS / Git Bash:

```bash
echo 'int run_all_tests(); int main(){return run_all_tests();}' | g++ -std=c++17 -x c++ - -x none *.cpp -o run_tests
./run_tests
```

Windows:

```powershell
'int run_all_tests(); int main(){return run_all_tests();}' | g++ -std=c++17 -x c++ - -x none (Get-ChildItem *.cpp).Name -o run_tests
.\run_tests.exe
```

Expected result: the last line printed is

```
==== BILAN : 64 OK, 0 KO ====
```

The program returns 0 if all tests pass, 1 otherwise.