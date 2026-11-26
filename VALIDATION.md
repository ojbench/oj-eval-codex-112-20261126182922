# Validation

- Solution: `src.hpp`, submitted as C++ for ACMOJ 1447.
- Parsing takes O(n) time and O(n + argc) space. Each argument owns a
  null-terminated character array; destruction frees all arrays and the pointer
  table. Only the allowed headers and original data members are used.
- Local tests passed with:
  `g++ -std=c++11 -Wall -Wextra -Werror -pedantic -fsanitize=address,undefined -g tests/arguments_test.cpp -o /tmp/problem112_test && /tmp/problem112_test`
- Tests cover empty commands, repeated spaces, long arguments, writable storage,
  duplicate process IDs, process removal, and shell destruction.
- The documented sample-data directory was unavailable.
- Repaired the supplied client's missing `submit_code` method before submission.

## Judge result

- Submission ID: **879601** (first and only attempt).
- Submitted solution commit: `4b9b47a5d3d5ab5188f78e7f7cac5210ed6fe4e6`.
- Result: **Accepted**, **100/100** (groups: 80/80 and 20/20).
- Reported total time: 692 ms; memory: 47,955,968 bytes.
- The POST response timed out, so the ID was recovered from the submissions API
  without resubmitting. The supplied client's status command confirmed the result.
- No repository edits or pushes occurred while submission/judging was underway.
