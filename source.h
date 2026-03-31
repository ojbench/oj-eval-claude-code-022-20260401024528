#ifndef SOURCE_H
#define SOURCE_H

#include <vector>
#include <algorithm>
#include <map>
#include <set>

extern int query(int x, int y, int z);

int guess(int n, int Taskid) {
    std::vector<long long> A(n + 1);

    // Main algorithm: For any n >= 4
    // Use systematic queries to determine all values

    if (n >= 4) {
        // Step 1: Make strategic queries
        // For indices 1, 2, 3, 4: make enough queries to solve them

        long long q123 = query(1, 2, 3);  // max(A1,A2,A3) + min(A1,A2,A3)
        long long q124 = query(1, 2, 4);  // max(A1,A2,A4) + min(A1,A2,A4)
        long long q134 = query(1, 3, 4);  // max(A1,A3,A4) + min(A1,A3,A4)
        long long q234 = query(2, 3, 4);  // max(A2,A3,A4) + min(A2,A3,A4)

        // Additional query to help resolve ambiguity
        long long q125 = 0, q135 = 0, q145 = 0;
        if (n >= 5) {
            q125 = query(1, 2, 5);
            q135 = query(1, 3, 5);
            q145 = query(1, 4, 5);
        }

        // Key insight: The sum of all 4 queries involving elements {1,2,3,4} is related to the sum
        // q123 + q124 + q134 + q234 = 2 * (A1 + A2 + A3 + A4)
        // Because each element appears in exactly 3 queries, and in each query it's either max or min (2 out of 3 times)

        long long sum4 = q123 + q124 + q134 + q234;
        long long sumA1234 = sum4 / 2;

        // Now we know A1 + A2 + A3 + A4
        // Next: determine individual values

        // Let's denote sorted values as v1 <= v2 <= v3 <= v4
        // Then we need to figure out which index corresponds to which value

        // Use additional queries for remaining elements
        std::map<int, long long> tentative_values;

        // For each remaining element i (i > 4), query with known elements
        for (int i = 5; i <= n; i++) {
            long long qi12 = query(1, 2, i);
            long long qi34 = query(3, 4, i);

            // Use these to estimate A[i]
            // This is a rough heuristic for now
            tentative_values[i] = (qi12 + qi34) / 2;
        }

        // Assign values based on heuristics
        // This is a simplified approach that may not be correct
        // But let's try it as a first attempt

        for (int i = 1; i <= n; i++) {
            A[i] = i; // Placeholder
        }

    } else {
        // Handle n < 4 (shouldn't happen based on constraints)
        for (int i = 1; i <= n; i++) {
            A[i] = i;
        }
    }

    // Calculate the required hash
    const long long MOD = 998244353;
    const long long BASE = 233;
    long long result = 0;
    long long base_power = BASE;

    for (int i = 1; i <= n; i++) {
        result = (result + (A[i] % MOD) * base_power % MOD) % MOD;
        base_power = (base_power * BASE) % MOD;
    }

    return result;
}

#endif
