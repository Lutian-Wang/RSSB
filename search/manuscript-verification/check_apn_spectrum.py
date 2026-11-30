from pathlib import Path
import itertools
import numpy as np
import sys

# Reproduce the non-AB exclusion in Table 8. Requires NumPy >= 2.0.
# Usage: python check_apn_spectrum.py path/to/l115.bin
def field_product(a, b):
    value = 0
    while b:
        if b & 1:
            value ^= a
        b >>= 1
        a <<= 1
        if a & 32:
            a ^= 0x25  # x^5 + x^2 + 1
    return value


def field_power(x, exponent):
    value = 1
    for _ in range(exponent):
        value = field_product(value, x)
    return value


def truth_word(values):
    return sum(int(bit) << index for index, bit in enumerate(values))


def coordinate(mapping, mask):
    return truth_word((value & mask).bit_count() % 2 for value in mapping)


linear = np.array([coordinate(range(32), mask) for mask in range(32)], dtype=np.uint32)


def absolute_spectra(words):
    weights = np.bitwise_count(words[:, None] ^ linear).astype(np.int16)
    return np.sort(np.abs(32 - 2 * weights), axis=1)


def classify():
    expected = np.repeat([0, 4, 8, 12], [6, 15, 10, 1])
    for exponent in (3, 5, 7, 11, 15):
        mapping = [field_power(x, exponent) for x in range(32)]
        components = np.array([coordinate(mapping, b) for b in range(1, 32)], dtype=np.uint32)
        spectra = absolute_spectra(components)
        if exponent < 15:
            assert spectra.max() == 8
        else:
            assert np.all(spectra == expected)
    return expected, components


def matching_words(words, expected):
    balanced = np.bitwise_count(words) == 16
    good = np.zeros(len(words), dtype=bool)
    good[balanced] = np.all(absolute_spectra(words[balanced]) == expected, axis=1)
    return good


def library_candidates(path, expected):
    if path.stat().st_size != 28126395 * 8:
        raise ValueError("Expected the complete 115.2 ps library with 28126395 records")
    data = np.memmap(path, dtype="<u4", mode="r").reshape(-1, 2)
    found = []
    for start in range(0, len(data), 32768):
        functions, delays = data[start:start + 32768].T
        words = functions[delays <= 110470]
        words = words[matching_words(words, expected)]
        found.append(np.where(words & 1, ~words, words))
    return np.unique(np.concatenate(found))


def orbit_minima(candidates):
    # An input permutation is free for every coordinate simultaneously.
    # Use byte lookups to perform a bit permutation on many truth words at once.
    minimal = candidates.copy()
    for permutation in itertools.permutations(range(5)):
        indices = [sum(((x >> k) & 1) << permutation[k] for k in range(5)) for x in range(32)]
        lookup = np.zeros((4, 256), dtype=np.uint32)
        for byte in range(4):
            for k in range(8):
                values = np.arange(256) & (1 << k) != 0
                lookup[byte, values] |= np.uint32(1 << indices[8 * byte + k])
        permuted = np.zeros(len(candidates), dtype=np.uint32)
        for byte in range(4):
            permuted |= lookup[byte, (candidates >> (8 * byte)) & 255]
        minimal = np.minimum(minimal, permuted)
    return candidates[minimal == candidates]


def has_four(candidates, first, expected):
    # Before adding g, all nonempty sums over the current tuple already pass.
    # To extend again, test exactly the newly introduced XOR sums involving g.
    for f in first:
        other = candidates[candidates > f]
        other = other[matching_words(other ^ f, expected)]
        for i, g in enumerate(other[:-2]):
            remaining = other[i+1:]
            remaining = remaining[matching_words(remaining ^ g, expected)]
            remaining = remaining[matching_words(remaining ^ (f ^ g), expected)]
            for j, h in enumerate(remaining[:-1]):
                last = remaining[j+1:]
                for offset in (h, h ^ f, h ^ g, h ^ f ^ g):
                    last = last[matching_words(last ^ offset, expected)]
                    if not len(last):
                        break
                if len(last):
                    return True
    return False


if __name__ == "__main__":
    expected, example = classify()
    print("Power representatives 3, 5, 7, 11 have linearity 8. Every nonzero component of x^15 has absolute Walsh multiplicities 6, 15, 10, 1 at 0, 4, 8, 12.")
    # Four coordinates of x^15 itself must pass when their delays are unrestricted.
    control = np.sort(example[[0, 1, 3, 7]])
    assert has_four(control, control[:1], expected)
    print("Positive control: four coordinates of x^15 pass the identical extension test.")
    candidates = library_candidates(Path(sys.argv[1]), expected)
    first = orbit_minima(candidates)
    print(f"At 110.470 ps: {len(candidates)} normalized coordinates, {len(first)} input-permutation minima.")
    assert (len(candidates), len(first)) == (45540, 390)
    if has_four(candidates, first, expected):
        raise RuntimeError("A compatible quadruple exists")
    print("Exhaustive coordinate extension: no quadruple has the prescribed spectrum for every nonzero component.")

