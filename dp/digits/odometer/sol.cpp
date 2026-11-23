// USACO Guide's solution converted to iterative by Gemini 2.5 Pro

#include <bits/stdc++.h>

using namespace std;
using ll = long long;

ll dp[20][50][2][2]; // dp[pos][k][under][started]
string num;

/**
 * Iteratively calculate the number of sequences whose digits consist of at least half targ.
 * If targ2 is not -1, then calculate the number of sequences whose digits are
 * exactly half targ and half targ2.
 */
ll solve_dp_iterative(int targ, int targ2) {
	memset(dp, 0, sizeof(dp));

	for (int pos = num.size(); pos >= 0; --pos) {
		for (int k = 0; k < 50; ++k) {
			for (int under = 0; under < 2; ++under) {
				for (int started = 0; started < 2; ++started) {
					// Base case: we have constructed a full number
					if (pos == num.size()) {
						if (!started) { continue; } // 0 is not interesting
						if (targ2 != -1) {
							dp[pos][k][under][started] = (k == 20);
						} else {
							dp[pos][k][under][started] = (k >= 20);
						}
						continue;
					}

					// Transition: build the number digit by digit
					ll current_ans = 0;
					int limit = under ? 9 : (num[pos] - '0');

					for (int digit = 0; digit <= limit; ++digit) {
						bool next_under = under || (digit < limit);
						bool next_started = started || (digit != 0);

						if (next_started && targ2 != -1 && digit != targ && digit != targ2) {
							continue;
						}

						int next_k = k;
						if (next_started) {
							next_k = (targ == digit) ? k + 1 : k - 1;
						}
						
						current_ans += dp[pos + 1][next_k][next_under][next_started];
					}
					dp[pos][k][under][started] = current_ans;
				}
			}
		}
	}
	// The answer is the result of the initial state from the recursive version
	return dp[0][20][0][0];
}


/** Count interesting sequences that are less or equal ubound */
ll count_interesting_to(ll ubound) {
	if (ubound == 0) return 0;
	num = to_string(ubound);
	ll ans = 0;
	for (int i = 0; i <= 9; i++) {
		ans += solve_dp_iterative(i, -1);
	}

	/*
	 * If a sequence's digits consist of exactly half i and half j, then it will
	 * be counted twice. We have to subtract duplicates to avoid overcount.
	 */
	ll duplicates = 0;
	for (int i = 0; i <= 9; i++) {
		for (int j = i + 1; j <= 9; j++) { // Small optimization: j > i avoids double counting pairs
			duplicates += solve_dp_iterative(i, j);
		}
	}
	return ans - duplicates;
}

int main() {
	// freopen("odometer.in", "r", stdin);
	// freopen("odometer.out", "w", stdout);

	ll X, Y;
	cin >> X >> Y;
	cout << count_interesting_to(Y) - count_interesting_to(X - 1) << endl;
}
