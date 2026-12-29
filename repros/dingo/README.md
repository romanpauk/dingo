# Dingo reproducers

Each standalone case has two commands in `run.sh`, one for `g++` and one for `ftlc`.
Run them from the case folder with both compilers on `PATH`. They compile and run with
`-std=c++23 -O3` and put outputs under `build/scratch/`.

```sh
cd alias-partial-specialization
sh run.sh
```

The compiler cases pass with GCC 16.2.1 and patched FTLC `c571ca8`. Each case fails with
FTLC `7b405b3` and [upstream FTLC 0.5.3](https://github.com/rysana-os/ftlc/releases/tag/0.5.3).
The move-only wrapper case needs a C++23 standard library with `std::move_only_function`.
The aggregate-reference case builds on both failing FTLC versions and exits with status 1.

| Folder | Failure | FTLC fix |
| --- | --- | --- |
| [member-template-scope](member-template-scope) | An unqualified name in a dependent non-type parameter is looked up outside the member template's class. | `5179c16` |
| [alias-partial-specialization](alias-partial-specialization) | Alias parsing causes deduction to miss a valid class partial specialization. | `d079047` |
| [conversion-template-noexcept](conversion-template-noexcept) | The exception specification of an unselected conversion template is evaluated too early. | `fa85f42` |
| [aggregate-reference-initialization](aggregate-reference-initialization) | Aggregate initialization selects a conversion with the wrong reference qualifiers. | `25689b2` |
| [conversion-to-lvalue-reference](conversion-to-lvalue-reference) | Overload resolution misses a conversion template that yields a non-const lvalue reference. | `eb3edda` |
| [move-only-function-ref-qualifier](move-only-function-ref-qualifier) | An unrelated `&&` qualifier changes the signature of a `std::move_only_function` instantiated through an alias. | `1836c47` |
| [tu-local-partial-specialization](tu-local-partial-specialization) | A partial specialization declared in one source file leaks into the next source file during link. The commands put the file containing the specialization first. | `c571ca8` |

## Dingo completeness check

[dingo-completeness-across-tus](dingo-completeness-across-tus) runs the original case
with `resolver.cpp` first. The same template specialization has different meanings in
the two translation units, which violates the one-definition rule. GCC accepts the
example, and FTLC reports the completeness assertion. Add `-DDIRECT_REGISTRATION_CHECK`
to either compiler command to test the corrected registration check. [C++
point-of-instantiation rule](https://eel.is/c++draft/temp.point#7)
