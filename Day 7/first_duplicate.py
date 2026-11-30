from __future__ import annotations
from typing import List, Optional, Set

import sys


def first_duplicate(values: List[int]) -> Optional[int]:
    seen: Set[int] = set()
    for value in values:
        if value in seen:
            return value
        seen.add(value)
    return None


def main() -> None:
    data = list(map(int, sys.stdin.buffer.read().split()))
    if not data:
        return
    n = data[0]
    if n < 0 or len(data) < n + 1:
        print("Invalid input")
        return

    answer = first_duplicate(data[1:n + 1])
    if answer is None:
        print("No duplicate found")
    else:
        print(f"First duplicate: {answer}")


if __name__ == "__main__":
    main()



