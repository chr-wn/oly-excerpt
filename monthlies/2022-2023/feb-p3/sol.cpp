#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007;

int compare(char a, char b) {
  if (a > b) return 2;
  if (a == b) return 1;
  return 0;
}

// limit is upper bound on fj's final number (B and A-1)
// digits[300] are the papers with digits to choose from
vector<vector<ll>> solve(string limit, string digits) {
  int digits_len = digits.length();
  int limit_len = limit.length();
  vector<vector<ll>> answers(digits_len, vector<ll>(digits_len, 0));
  for (int j = 0; j < digits_len; j++) { // left side of query
    // dp[x][y][c] = left,right in fj's num. c means under,equal,over
    vector<vector<vector<ll>>> dp(limit_len, vector<vector<ll>>(limit_len, vector<ll>(3, 0)));
    for (int k = j; k < digits_len; k++) { // right side of query
      // pull dp to simulate inserting digits[ki
      for (int x = 0; x < limit_len; x++) { // left side of fj's curr num
        for (int y = limit_len - 1; y > x; y--) { // right-most in fj's curr num
          // prepend digit[k]
          if (digits[k] > limit[x]) {
            for (int c = 0; c <= 2; c++) {
              dp[x][y][2] += dp[x + 1][y][c];
            }
          } else if (digits[k] == limit[x]) {
            for (int c = 0; c <= 2; c++) {
              dp[x][y][c] += dp[x + 1][y][c];
            }
          } else {
            for (int c = 0; c <= 2; c++) {
              dp[x][y][0] += dp[x + 1][y][c];
            }
          }
          // append digits[k]
          dp[x][y][2] += dp[x][y - 1][2];
          dp[x][y][compare(digits[k], limit[y])] += dp[x][y - 1][1];
          dp[x][y][0] += dp[x][y - 1][0];
          // mods
          for (int c = 0; c <= 2; c++) {
            dp[x][y][c] %= MOD;
          }
        }
      }
      // begin a new number using digits[k]
      for (int x = 0; x < limit_len; x++) {
        dp[x][x][compare(digits[k], limit[x])] += 2;
        dp[x][x][compare(digits[k], limit[x])] %= MOD;
      }
      // update ans for query (j,k)
      for (int x = 0; x < limit_len; x++) {
        answers[j][k] += dp[x][limit_len - 1][0];
        answers[j][k] += dp[x][limit_len - 1][1];
        if (x != 0) {
          answers[j][k] += dp[x][limit_len - 1][2];
        }
        answers[j][k] %= MOD;
      }
    }
  }
  return answers;
}

int main() {
  int n; ll a, b; cin >> n >> a >> b;
  string digits = "";
  for (int i = 0; i < n; i++) {
    string temp; cin >> temp;
    digits += temp;
  }
  string limit_left = to_string(a - 1);
  string limit_right = to_string(b);
  vector<vector<ll>> answersLeft = solve(limit_left, digits);
  vector<vector<ll>> answersRight = solve(limit_right, digits);
  int q; cin >> q;
  while (q--) {
    int l, r; cin >> l >> r; l--; r--;
    ll answer = answersRight[l][r] - answersLeft[l][r];
    answer += MOD; answer %= MOD;
    cout << answer << '\n';
  }
}
