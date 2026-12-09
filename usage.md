# SmartCalc library usage

`SmartCalc.a` is a static C++20 library built from every source file in
`src/model`. It contains the calculator, credit, deposit, and graph models plus
a C-compatible facade for use from other languages.

The only public header is `src/model/smartcalc.h`. It includes all model
headers for C++ consumers and declares the `extern "C"` API used by Go, Java,
Python, and C#.

## Requirements

- A C++20 compiler (`g++` or `clang++`)
- GNU Make and `ar`
- GoogleTest development headers and libraries for the unit tests
- A JDK for the Java/JNI example
- Go, Python 3, or a .NET SDK for the corresponding examples

## Build

Run the commands from the repository root:

```sh
make -C src lib       # creates src/build/SmartCalc.a
make -C src shared    # creates src/build/libSmartCalc.so (optional)
```

`make -C src lib` builds only the model library. It does not build the Qt GUI
or the tests. The shared library is built from the same object files with
`-fPIC` and is convenient for Python, C#, and other runtimes that load native
libraries at run time.

To remove all build products:

```sh
make -C src clean
```

The compiler and flags can be overridden:

```sh
make -C src lib CXX=clang++ CXXFLAGS="-std=c++20 -O2 -fPIC"
```

## Test

The tests in `src/tests` are built as a separate executable that links against
`SmartCalc.a`:

```sh
make -C src lib-tests   # creates src/build/s21_model_tests
make -C src test-lib    # builds and runs the tests
```

`make -C src tests` is an alias for `test-lib`. The old CMake test flow is
still available as `make -C src cmake-tests`.

To use a non-default GoogleTest location:

```sh
make -C src tests GTEST_LIBS="-L/opt/gtest/lib -lgtest -lgtest_main -pthread -lm"
```

## C API overview

```c
#include "smartcalc.h"

smartcalc_calc_result smartcalc_calculate(const char* expression, double x);

smartcalc_error smartcalc_credit_calculate(
    const smartcalc_credit_input* input, smartcalc_credit_result* result);
void smartcalc_credit_result_free(smartcalc_credit_result* result);

smartcalc_error smartcalc_deposit_calculate(
    const smartcalc_deposit_input* input, smartcalc_deposit_result* result);

smartcalc_error smartcalc_graph_generate(const char* expression, double x_min,
                                         double x_max, double y_min,
                                         double y_max, int sample_count,
                                         smartcalc_graph_result* result);
void smartcalc_graph_result_free(smartcalc_graph_result* result);

const char* smartcalc_error_message(smartcalc_error error);
```

`SMARTCALC_OK` is zero; every other value is an error. Use
`smartcalc_error_message` to obtain a readable description.

The credit and graph functions allocate their result arrays. Always release
them with the matching `*_free` function. A result is safe to free even after
an error, and the free functions reset the structure.

## C and C++

The header works from both languages. C consumers see only the C API; C++
consumers also see the original `s21::CalcModel`, `s21::CreditModel`,
`s21::DepositModel`, and `s21::GraphModel` classes.

```c
#include <stdio.h>
#include "smartcalc.h"

int main(void) {
  smartcalc_calc_result r = smartcalc_calculate("sqrt(2)*sqrt(2)", 0.0);
  if (r.error != SMARTCALC_OK) {
    fprintf(stderr, "%s\n", smartcalc_error_message(r.error));
    return 1;
  }
  printf("%.10f\n", r.value);
  return 0;
}
```

Build:

```sh
gcc app.c -Isrc/model src/build/SmartCalc.a -lstdc++ -lm -o app
./app
```

For a C++ translation unit, omit `-lstdc++` when your compiler driver already
links it:

```sh
g++ app.cpp -Isrc/model src/build/SmartCalc.a -lm -o app
```

Direct C++ class usage:

```cpp
#include "smartcalc.h"

s21::CalcModel model;
s21::CalcResult r = model.Calculate("sin(x)^2+cos(x)^2", 0.5);
```

## Go (cgo)

Go can link `SmartCalc.a` directly. Put the following in a Go file and adjust
the paths to the checkout:

```go
package main

/*
#cgo CFLAGS: -I/path/to/CPP3_SmartCalc_v2.0-1/src/model
#cgo LDFLAGS: /path/to/CPP3_SmartCalc_v2.0-1/src/build/SmartCalc.a -lstdc++ -lm
#include <stdlib.h>
#include "smartcalc.h"
*/
import "C"

import (
	"fmt"
	"log"
	"unsafe"
)

func main() {
	expression := C.CString("2+3*4")
	defer C.free(unsafe.Pointer(expression))

	result := C.smartcalc_calculate(expression, 0)
	if result.error != C.SMARTCALC_OK {
		log.Fatal(C.GoString(C.smartcalc_error_message(result.error)))
	}
	fmt.Println(float64(result.value))
}
```

Build and run:

```sh
CGO_ENABLED=1 go build -o smartcalc-go .
./smartcalc-go
```

`C.CString` allocations must be freed with `C.free`. The `-lstdc++` linker
flag is required because the archive contains C++ code.

## Java (JNI)

Java cannot load a static archive directly. Link `SmartCalc.a` into a JNI
shared library, then load that library from Java.

`com/example/SmartCalc.java`:

```java
package com.example;

public final class SmartCalc {
    static {
        System.loadLibrary("smartcalcnative");
    }

    private SmartCalc() {}

    public static native double calculate(String expression, double x);
}
```

`SmartCalcNative.cpp`:

```cpp
#include <jni.h>

#include "smartcalc.h"

extern "C" JNIEXPORT jdouble JNICALL
Java_com_example_SmartCalc_calculate(JNIEnv* env, jclass, jstring expression,
                                     jdouble x) {
  const char* text = env->GetStringUTFChars(expression, nullptr);
  if (text == nullptr) return 0.0;

  smartcalc_calc_result result = smartcalc_calculate(text, x);
  env->ReleaseStringUTFChars(expression, text);

  if (result.error != SMARTCALC_OK) return 0.0;
  return result.value;
}
```

Build the bridge and run:

```sh
g++ -std=c++20 -fPIC -shared \
    -I"$JAVA_HOME/include" -I"$JAVA_HOME/include/linux" -Isrc/model \
    SmartCalcNative.cpp src/build/SmartCalc.a \
    -o libsmartcalcnative.so -lstdc++ -lm

javac -d . com/example/SmartCalc.java Main.java
java -Djava.library.path=. -cp . Main
```

For production JNI code, add native methods that return the error code or a
structured result instead of returning `0.0` on failure.

## Python (ctypes)

Build the shared library, then load it with `ctypes`:

```sh
make -C src shared
```

```python
import ctypes as C

lib = C.CDLL("./src/build/libSmartCalc.so")

class CalcResult(C.Structure):
    _fields_ = [("value", C.c_double), ("error", C.c_int)]

lib.smartcalc_calculate.argtypes = [C.c_char_p, C.c_double]
lib.smartcalc_calculate.restype = CalcResult
lib.smartcalc_error_message.argtypes = [C.c_int]
lib.smartcalc_error_message.restype = C.c_char_p

result = lib.smartcalc_calculate(b"2+3*4", 0.0)
if result.error != 0:
    raise RuntimeError(lib.smartcalc_error_message(result.error).decode())
print(result.value)
```

Credit example, including the allocated payment schedule:

```python
class CreditInput(C.Structure):
    _fields_ = [
        ("amount", C.c_double),
        ("term_months", C.c_int),
        ("annual_rate_percent", C.c_double),
        ("type", C.c_int),  # 0 = annuity, 1 = differentiated
    ]

class CreditResult(C.Structure):
    _fields_ = [
        ("monthly_payments", C.POINTER(C.c_double)),
        ("monthly_payments_count", C.c_size_t),
        ("overpayment", C.c_double),
        ("total_payment", C.c_double),
        ("error", C.c_int),
    ]

lib.smartcalc_credit_calculate.argtypes = [
    C.POINTER(CreditInput), C.POINTER(CreditResult)
]
lib.smartcalc_credit_calculate.restype = C.c_int
lib.smartcalc_credit_result_free.argtypes = [C.POINTER(CreditResult)]

request = CreditInput(1000.0, 2, 24.0, 0)
result = CreditResult()
lib.smartcalc_credit_calculate(C.byref(request), C.byref(result))
try:
    if result.error != 0:
        raise RuntimeError(lib.smartcalc_error_message(result.error).decode())
    payments = [result.monthly_payments[i]
                for i in range(result.monthly_payments_count)]
    print(payments, result.total_payment)
finally:
    lib.smartcalc_credit_result_free(C.byref(result))
```

Deposit and graph structures follow the same pattern. See `smartcalc.h` for the
exact field order.

## C# (P/Invoke)

Build the shared library and place `libSmartCalc.so` somewhere the runtime can
find it, for example next to the executable or in a directory listed in
`LD_LIBRARY_PATH`:

```sh
make -C src shared
export LD_LIBRARY_PATH="$PWD/src/build:$LD_LIBRARY_PATH"
```

```csharp
using System;
using System.Runtime.InteropServices;

[StructLayout(LayoutKind.Sequential)]
struct CalcResult
{
    public double Value;
    public int Error;
}

static class SmartCalc
{
    const string Lib = "libSmartCalc.so";

    [DllImport(Lib, CallingConvention = CallingConvention.Cdecl,
               EntryPoint = "smartcalc_calculate", CharSet = CharSet.Ansi)]
    static extern CalcResult NativeCalculate(string expression, double x);

    [DllImport(Lib, CallingConvention = CallingConvention.Cdecl,
               EntryPoint = "smartcalc_error_message")]
    static extern IntPtr NativeErrorMessage(int error);

    public static double Calculate(string expression, double x = 0.0)
    {
        CalcResult result = NativeCalculate(expression, x);
        if (result.Error != 0)
        {
            string message = Marshal.PtrToStringAnsi(
                NativeErrorMessage(result.Error));
            throw new InvalidOperationException(message);
        }
        return result.Value;
    }
}

class Program
{
    static void Main()
    {
        Console.WriteLine(SmartCalc.Calculate("2+3*4"));
    }
}
```

Run with:

```sh
dotnet run
```

For credit results, mirror `CreditResult` with `IntPtr` for
`monthly_payments`, `UIntPtr` (or `nuint`) for `monthly_payments_count`, and use
`Marshal.Copy` to read the array before calling
`smartcalc_credit_result_free`.

On Windows the archive/header are the same, but the shared library must be
built as a DLL and the `DllImport` name changed to `SmartCalc.dll`.
