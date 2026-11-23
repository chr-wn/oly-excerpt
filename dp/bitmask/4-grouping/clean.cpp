#include <bits/stdc++.h>
using namespace std;
using ll = long long;
#define chmax(x, y) x = max(x, y)

signed main() {
  ll n; cin >> n;
  vector<vector<ll>> a(n,vector<ll>(n));
  for (auto &i : a) {
    for (auto &j : i) {
      cin >> j;
    }
  }
  vector<ll> dp(1<<n);
  // if all elements in each subset were combined
  for (ll mask=0; mask<1<<n; ++mask) {
    ll combined_score=0;
    for (ll i=0; i<n; ++i) {
      for (ll j=i; j<n; ++j) {
        if (mask&(1<<i) && mask&(1<<j)) {
          combined_score += a[i][j];
        }
      }
    }
    dp[mask]=combined_score;
  }
  // if instead two (or more) subsets were *not* combined
  for (ll mask=0; mask<1<<n; ++mask) {
    for (ll submask=(mask-1)&mask; submask>0; submask=(submask-1)&mask) {
      ll complement=mask^submask;
      chmax(dp[mask],dp[submask]+dp[complement]);
    }
  }
  cout << dp[(1<<n)-1] << '\n';
}
