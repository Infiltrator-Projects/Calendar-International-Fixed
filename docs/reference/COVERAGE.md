# International Fixed Calendar · completeness register

| ID | Capability | Rule | Verification | Evidence |
| --- | --- | --- | --- | --- |
| 01 | Dates and period lengths | [Construction](README.md#construction-and-inverse-conversion) | [rules.hpp](../../tests/rules.hpp) | Compared with independent rules |
| 02 | Period and year movement | [Worked example](README.md#worked-example) | [contract.cpp](../../tests/contract.cpp) | Forward and reverse, with clipping |
| 03 | Presentation | [Reference](README.md) | checked_text and exact face checks | Sampled, translation coverage is partial |
| 04 | Failure and storage | [Buffer rules](README.md#buffer-and-failure-contract) | loader.hpp and the public callbacks | Bounds, terminator, rejected writes |
| 05 | Interface and isolation | [C interface](README.md#provider-interface) | tools/verify.sh and loader.hpp | Metadata, exports and dynamic dependencies |
| 06 | Concurrent calls | [Rebuild](REBUILD.md) | concurrent, extended mode | Eight workers and 80000 calls |
| 07 | Cost and compiler feedback | [Method](REBUILD.md#qualification-of-the-maintained-module) | benchmark.cpp and train.cpp | Measurement only |
| 08 | Historical applicability | [Scope](README.md#scope-and-uncertainty) | Published cases and variant review | Bounded by the cited evidence |
| 09 | Independent replacement | [Exercise](REBUILD.md#independent-implementation-exercise) | make conformance | Procedure supplied, separate rebuild required |

## Measured domain

The independent [period generator](../../tests/rules.hpp) constructs a forward sequence from the declared epoch, month rules or dated almanac. The extended suite checks **146,097 consecutive days**, JDN 2378497 through 2524593, in 5,200 represented periods. It checks every field and period start, walks both directions by one and seven periods and checks neighbouring years where the target is within the evidence. Boundary months can contribute partial data. A separate endpoint test exercises the public range and the invalid values immediately outside it.

For one independent presentation check, take JDN 2460676. The full English face must be `Year Day, 2024`. For each selected display boundary the harness checks all five part codes, exact-fit and short buffers and preservation of sentinel bytes. The extended run also repeats field comparisons across eight threads.

## What a passing result establishes

This is a reform proposal. Historical dates were not automatically issued under it. Passing events through the interface must preserve their absolute order, including across days outside the proposed week.

The register separates model conformance, translation checks, implementation safety and historical scope. Presentation coverage samples the languages and operations indicated by the executable cases. Numeric computation outside the measured sequence, alternative historical conventions, and future rulings require separate evidence. Report changes in scope alongside the corresponding rule, examples and tests.
