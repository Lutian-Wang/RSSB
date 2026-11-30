#include <algorithm>
#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <vector>

using Word = std::uint32_t;
constexpr std::array<Word, 5> swap_masks{0x55555555, 0x33333333, 0x0f0f0f0f, 0x00ff00ff, 0x0000ffff};
constexpr std::array<unsigned, 5> exponents{3, 5, 7, 11, 15};
constexpr std::array<unsigned, 3> bounds{105706, 110470, 110471};
constexpr std::uint64_t expected_records = 28126395;
constexpr unsigned expected_bases = 83328;

unsigned multiply(unsigned left, unsigned right) {
    unsigned result = 0;
    while (right) {
        if (right & 1) result ^= left;
        right >>= 1;
        left <<= 1;
        if (left & 32) left ^= 0x25;
    }
    return result;
}

unsigned packed_index(Word truth) {
    if (truth & 1) truth = ~truth;
    return (truth >> 1) & 0x3fffffff;
}

class Checker {
    std::vector<std::uint8_t> speeds = std::vector<std::uint8_t>(std::size_t{1} << 28);
    std::array<std::array<unsigned, 32>, 5> powers{};
    std::array<unsigned, 5> columns{};
    std::array<std::array<std::uint64_t, 3>, 5> hits{};
    unsigned bases = 0;

    unsigned lookup(Word truth) const {
        const unsigned index = packed_index(truth);
        return (speeds[index >> 2] >> ((index & 3) * 2)) & 3;
    }

    void scan_basis() {
        ++bases;
        std::array<unsigned, 32> images{};
        for (unsigned mask = 1; mask < 32; ++mask) {
            images[mask] = images[mask & (mask - 1)] ^ columns[__builtin_ctz(mask)];
        }
        for (unsigned family = 0; family < powers.size(); ++family) {
            std::array<Word, 5> coordinates{};
            for (unsigned input = 0; input < 32; ++input) {
                const unsigned output = powers[family][images[input]];
                for (unsigned bit = 0; bit < 5; ++bit) {
                    coordinates[bit] |= Word((output >> bit) & 1) << input;
                }
            }
            std::array<Word, 32> components{};
            std::array<std::array<Word, 3>, 32> eligible{};
            for (unsigned mask = 1; mask < 32; ++mask) {
                components[mask] = components[mask & (mask - 1)] ^ coordinates[__builtin_ctz(mask)];
                std::array<Word, 32> translated{};
                translated[0] = components[mask];
                for (unsigned offset = 0; offset < 32; ++offset) {
                    if (offset) {
                        const unsigned bit = __builtin_ctz(offset);
                        const unsigned shift = 1u << bit;
                        const Word pattern = swap_masks[bit];
                        const Word prev = translated[offset & (offset - 1)];
                        translated[offset] = ((prev & pattern) << shift) | ((prev >> shift) & pattern);
                    }
                    const unsigned category = lookup(translated[offset]);
                    if (category) eligible[offset][category - 1] |= Word{1} << mask;
                }
            }
            for (const auto& categories : eligible) {
                std::array<unsigned, 5> pivots{};
                unsigned rank = 0;
                for (unsigned category = 0; category < bounds.size(); ++category) {
                    for (Word pending = categories[category]; pending && rank < 5; pending &= pending - 1) {
                        for (unsigned mask = __builtin_ctz(pending); mask;) {
                            const unsigned pivot = __builtin_ctz(mask);
                            if (pivots[pivot]) mask ^= pivots[pivot];
                            else {
                                pivots[pivot] = mask;
                                ++rank;
                                break;
                            }
                        }
                    }
                    if (rank == 5) ++hits[family][category];
                }
            }
        }
    }

    void enumerate(unsigned depth, unsigned next, Word span) {
        if (depth == columns.size()) {
            scan_basis();
            return;
        }
        for (unsigned candidate = next; candidate < 32; ++candidate) {
            if (span & (Word{1} << candidate)) continue;
            Word extended = span;
            for (Word remaining = span; remaining; remaining &= remaining - 1) {
                extended |= Word{1} << (__builtin_ctz(remaining) ^ candidate);
            }
            columns[depth] = candidate;
            enumerate(depth + 1, candidate + 1, extended);
        }
    }

public:
    bool run(const char* path) {
        std::ifstream input(path, std::ios::binary);
        if (!input) return false;
        std::array<Word, 2> record{};
        std::uint64_t records = 0;
        while (input.read(reinterpret_cast<char*>(record.data()), sizeof(record))) {
            ++records;
            const auto truth = record[0];
            const auto latency = record[1];
            if (latency > bounds.back() || __builtin_popcount(truth) != 16) continue;
            const auto category = 1 + (latency > bounds[0]) + (latency > bounds[1]);
            const unsigned index = packed_index(truth);
            const unsigned shift = (index & 3) * 2;
            auto& packed = speeds[index >> 2];
            const int old = (packed >> shift) & 3;
            if (!old || category < old) packed = (packed & ~(3u << shift)) | (category << shift);
        }
        if (records != expected_records || input.gcount()) return false;
        std::cout << "Loaded " << records << " records; one CPU thread.\n" << std::flush;
        for (unsigned family = 0; family < exponents.size(); ++family) {
            for (unsigned value = 0; value < 32; ++value) {
                unsigned result = 1;
                for (unsigned count = 0; count < exponents[family]; ++count) result = multiply(result, value);
                powers[family][value] = result;
            }
        }
        enumerate(0, 1, 1);
        if (bases != expected_bases) return false;
        std::cout << bases << " input matrices x 32 translations = " << bases * 32 << " per affine class\n";
        std::cout << "exponent";
        for (const auto bound : bounds) std::cout << "\t<= " << std::fixed << std::setprecision(3) << bound / 1000.0 << " ps";
        std::cout << '\n';
        for (unsigned family = 0; family < hits.size(); ++family) {
            std::cout << exponents[family];
            for (const auto count : hits[family]) std::cout << '\t' << count;
            std::cout << '\n';
        }
        return true;
    }
};

int main(int argc, char** argv) {
    if (argc == 2 && Checker().run(argv[1])) return 0;
    std::cerr << "Expected one complete little-endian exact5_pkg l115.bin and 83328 input bases.\n";
    return 1;
}
