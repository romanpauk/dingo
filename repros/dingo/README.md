# Dingo reproducers

Each folder contains a standalone C++ program and a `run.sh` that compiles and runs it.
No Dingo checkout or test framework is required. Pass a compiler name or path as the
first argument. The default compiler is `g++`, or `CXX` when set. The scripts use `-O3`
and put outputs under the case's `build/scratch/`. Set `BUILD_DIR` to use another
directory.

```sh
./alias-partial-specialization/run.sh g++
./alias-partial-specialization/run.sh ftlc
```

The compiler cases pass with GCC 16.2.1 and FTLC `c571ca8`. FTLC `7b405b3` reproduces
the failure in each case. The move-only wrapper case needs a C++23 standard library with
`std::move_only_function`. The other cases use C++17. The aggregate-reference case
builds on baseline FTLC and exits with status 1 when run.

| Folder | Failure | FTLC fix |
| --- | --- | --- |
| [member-template-scope](member-template-scope) | An unqualified name in a dependent non-type parameter is looked up outside the member template's class. | `5179c16` |
| [dependent-subscript](dependent-subscript) | A dependent array subscript is checked against a placeholder before substitution. | `77b8144` |
| [alias-partial-specialization](alias-partial-specialization) | Alias parsing causes deduction to miss a valid class partial specialization. | `d079047` |
| [conversion-template-noexcept](conversion-template-noexcept) | The exception specification of an unselected conversion template is evaluated too early. | `fa85f42` |
| [aggregate-reference-initialization](aggregate-reference-initialization) | Aggregate initialization selects a conversion with the wrong reference qualifiers. | `25689b2` |
| [conversion-to-lvalue-reference](conversion-to-lvalue-reference) | Overload resolution misses a conversion template that yields a non-const lvalue reference. | `eb3edda` |
| [move-only-function-ref-qualifier](move-only-function-ref-qualifier) | An unrelated `&&` qualifier changes the signature of a `std::move_only_function` instantiated through an alias. | `1836c47` |
| [tu-local-partial-specialization](tu-local-partial-specialization) | A partial specialization declared in one source file leaks into the next source file during link. The runner compiles the two files separately and links in both orders. | `c571ca8` |

## Dingo completeness check

[dingo-completeness-across-tus](dingo-completeness-across-tus) models both versions of
the Dingo code. `original` gives one template specialization different meanings in two
translation units, which violates the one-definition rule. GCC can accept the example
when compiling the files separately. FTLC reports the completeness assertion during
link. `corrected` checks completeness directly at registration and is the default. The
runner links the resolver object first. Reversing the objects exposes a separate FTLC
visibility issue. [C++ point-of-instantiation
rule](https://eel.is/c++draft/temp.point#7)

```sh
./dingo-completeness-across-tus/run.sh ftlc original
./dingo-completeness-across-tus/run.sh ftlc corrected
./dingo-completeness-across-tus/run.sh g++ corrected
```
