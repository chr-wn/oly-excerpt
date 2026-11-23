#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;

#define f first
#define s second
#define mod(a, b) (((a) % (b) + (b)) % (b))
#define chmax(x, y) x = max(x, y)
#define chmin(x, y) x = min(x, y)
#define all(a) (a).begin(), (a).end()
#define rall(a) (a).rbegin(), (a).rend()

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
template <class T>
using ordered_set =
    tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

const int MAX_N = 305;
const ll MOD = 1e9 + 7;
const int dx[4] = {1, 0, -1, 0}, dy[4] = {0, 1, 0, -1};

void setio(string s = "") {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  if (s.size()) {
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
  }
}

#ifdef LOCAL
#include "debug.h"
#endif

long long power(long long base, long long exp) {
  long long res = 1;
  base %= MOD;
  while (exp > 0) {
    if (exp % 2 == 1) res = (res * base) % MOD;
    base = (base * base) % MOD;
    exp /= 2;
  }
  return res;
}

int N;
ll A, B;
int a[MAX_N];

ll ans[2][MAX_N];
ll dp[20][20][3];
ll new_dp[20][20][3];

struct Query {
  int l, r, id;
};

void solve_dp(int l_start, int r_max, int type) {
  ll target_val = (type == 1) ? B : A - 1;
  if (target_val < 0) {
    for (int i = l_start; i <= r_max; ++i)
      ans[type][i] = 0;
    return;
  }
  string S = to_string(target_val);
  int lenS = S.length();

  memset(dp, 0, sizeof(dp));

  for (int i = l_start; i <= r_max; ++i) {
    int nd = a[i];

    memcpy(new_dp, dp, sizeof(dp));

    // Use a[i] to start a new number (2 ways: top/bottom)
    for (int j = 0; j < lenS; ++j) {
      int td = S[j] - '0';
      if (nd < td) {
        new_dp[j][j][0] = (new_dp[j][j][0] + 2) % MOD;
      } else if (nd == td) {
        new_dp[j][j][1] = (new_dp[j][j][1] + 2) % MOD;
      } else {
        new_dp[j][j][2] = (new_dp[j][j][2] + 2) % MOD;
      }
    }

    // Use a[i] to extend existing numbers
    for (int lo = 0; lo < lenS; ++lo) {
      for (int hi = lo; hi < lenS; ++hi) {
        for (int st = 0; st < 3; ++st) {
          if (dp[lo][hi][st] == 0)
            continue;

          // Prepend
          if (lo > 0) {
            int nlo = lo - 1;
            int td = S[nlo] - '0';
            int nst;
            if (nd < td) {
              nst = 0;
            } else if (nd > td) {
              nst = 2;
            } else { // nd == td
              nst = st;
            }
            new_dp[nlo][hi][nst] =
                (new_dp[nlo][hi][nst] + dp[lo][hi][st]) % MOD;
          }

          // Append
          if (hi < lenS - 1) {
            int nhi = hi + 1;
            int td = S[nhi] - '0';
            int nst;
            if (st != 1) { // if already smaller or larger, adding a less
                           // significant digit won't change that
              nst = st;
            } else { // st == 1, comparison depends on the new digit
              if (nd < td) {
                nst = 0;
              } else if (nd > td) {
                nst = 2;
              } else { // nd == td
                nst = 1;
              }
            }
            new_dp[lo][nhi][nst] =
                (new_dp[lo][nhi][nst] + dp[lo][hi][st]) % MOD;
          }
        }
      }
    }
    memcpy(dp, new_dp, sizeof(dp));

    ll current_ans = 0;

    // Correctly sum ways for numbers shorter than S
    for (int k = 1; k < lenS; ++k) {
      ll current_k_sum = 0;
      for (int lo = 0; lo + k - 1 < lenS; ++lo) {
        int hi = lo + k - 1;
        current_k_sum = (current_k_sum + dp[lo][hi][0]) % MOD;
        current_k_sum = (current_k_sum + dp[lo][hi][1]) % MOD;
        current_k_sum = (current_k_sum + dp[lo][hi][2]) % MOD;
      }
      // Divide by (lenS - k + 1) to correct for overcounting
      ll inv = power(lenS - k + 1, MOD - 2);
      ll total_k_ways = (current_k_sum * inv) % MOD;
      current_ans = (current_ans + total_k_ways) % MOD;
    }

    // Sum ways for numbers with the same length as S
    if (lenS > 0) {
      // These numbers are only compared against the full string S, so no
      // overcounting occurs.
      current_ans = (current_ans + dp[0][lenS - 1][0]) % MOD; // count < S
      current_ans = (current_ans + dp[0][lenS - 1][1]) % MOD; // count == S
    }

    ans[type][i] = current_ans;
  }
}

void solve() {
  cin >> N >> A >> B;
  for (int i = 1; i <= N; ++i) {
    cin >> a[i];
  }
  int Q;
  cin >> Q;
  vector<Query> queries(Q);
  for (int i = 0; i < Q; ++i) {
    cin >> queries[i].l >> queries[i].r;
    queries[i].id = i;
  }

  sort(all(queries), [](const Query &q1, const Query &q2) {
    if (q1.l != q2.l)
      return q1.l > q2.l;
    return q1.r < q2.r;
  });

  vector<ll> final_ans(Q);
  int current_l = N + 1;

  for (const auto &q : queries) {
    if (q.l < current_l) {
      current_l = q.l;
      solve_dp(current_l, N, 0); // count <= A-1
      solve_dp(current_l, N, 1); // count <= B
    }
    final_ans[q.id] = (ans[1][q.r] - ans[0][q.r] + MOD) % MOD;
  }

  for (int i = 0; i < Q; ++i) {
    cout << final_ans[i] << "\n";
  }
}

signed main() {
  setio();
  int tc = 1;
  // cin >> tc;
  while (tc--) {
    // cout << "tc 1:\n";
    solve();
  }
}
