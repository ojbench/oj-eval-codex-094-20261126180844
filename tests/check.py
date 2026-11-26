"""Check the published sample and generated images against a direct reference."""
from fractions import Fraction
from pathlib import Path
import random
import re
import subprocess
import sys

executable = sys.argv[1] if len(sys.argv) > 1 else "./build/code"


def run(data):
    return list(map(int, subprocess.check_output([executable], input=data.encode()).split()))


readme = Path("README.md").read_text()
sample_input, sample_output = re.findall(r"```\n(.*?)```", readme, re.S)[:2]
assert run(sample_input) == list(map(int, sample_output.split()))

rng = random.Random(2379)
for m, n in [(1, 1), (1, 40), (40, 1), (40, 40)] + [
    (rng.randint(1, 8), rng.randint(1, 8)) for _ in range(100)
]:
    pixels = [[rng.randint(0, 100) for _ in range(n)] for _ in range(m)]
    centers = [(3 * r + 1, 3 * c + 1, pixels[r][c])
               for r in range(m) for c in range(n)]
    expected = []
    for r in range(3 * m):
        for c in range(3 * n):
            if r % 3 == c % 3 == 1:
                expected.append(pixels[r // 3][c // 3])
                continue
            a, b = [], []
            for cr, cc, value in centers:
                distance = abs(r - cr) + abs(c - cc)
                if distance == 1:
                    a.append(value)
                elif distance == 2:
                    b.append(value)
            if not a or not b:
                values = a or b
                result = Fraction(sum(values), len(values))
            else:
                result = Fraction(4 * sum(a), 5 * len(a)) + Fraction(sum(b), 5 * len(b))
            expected.append(result.numerator // result.denominator)
    data = f"{m} {n}\n" + "\n".join(" ".join(map(str, row)) for row in pixels)
    assert run(data) == expected, (m, n)
print("Passed sample and 104 generated cases.")
