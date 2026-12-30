# International Fixed Calendar · model

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

The International Fixed Calendar associated with Moses Cotsworth distributes 52 weeks among thirteen identical months. Sol follows June. Each regular month starts on Sunday and ends on Saturday. Year Day and Leap Day are outside the regular week.

Align the start with Gregorian 1 January and retain its leap predicate. Use thirteen months of 28 ordinary days. Insert Leap Day after the first 168 days in a leap year, field month 6 day 29. Store Year Day as month 13 day 29. Both have special set. Shift all month starts after June by one on long years.

For inversion sum the actual period lengths up to M and add D−1. To compute the proposal’s weekday of a regular day remove all preceding extra days first, then take the remainder modulo seven. A special day has no proposed weekday. Navigation preserves the day coordinate where possible and clamps to the target period length.
