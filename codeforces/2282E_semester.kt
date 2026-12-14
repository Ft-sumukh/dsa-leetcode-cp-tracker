/**
 * Problem: Codeforces 2282E - Semester (Kotlin Solution)
 * Contest: Kotlin Heroes: Episode 15
 * URL: https://codeforces.com/contest/2282/problem/E
 * 
 * Status: Attempted / WA on samples 3, 5, 6, 7, 8 (user draft)
 * Note on Bug:
 * - Iterating forward (`i = 0; i += mid + 1`) forces attending class 0 and fails
 *   samples 3, 5, 6, 7, 8. Stepping backwards from `n.toInt() - 1 - mid`
 *   (`var i = n.toInt() - 1 - mid; while (i >= 0) { sum += a[i]; i -= mid + 1 }`)
 *   fixes the logic and passes all 8/8 samples.
 * 
 * Time Complexity: O(N log N)
 * Space Complexity: O(N)
 */

fun main() {
    val t = readLine()!!.toInt()

    repeat(t) {
        val (n, k) = readLine()!!.split(" ").map { it.toLong() }

        val a = readLine()!!.split(" ").map { it.toLong() }

        var low = 0
        var high = n.toInt()

        while (low < high) {
            val mid = (low + high) / 2

            var sum = 0L
            var i = 0

            while (i < n) {
                sum += a[i]
                i += mid + 1
            }

            if (sum <= k) {
                high = mid
            } else {
                low = mid + 1
            }
        }

        println(low)
    }
}
