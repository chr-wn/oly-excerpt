#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;

#define f first
#define s second
#define mod(a, b) (((a)%(b)+(b))%(b))
#define chmax(x, y) x = max(x, y)
#define chmin(x, y) x = min(x, y)
#define all(a) (a).begin(), (a).end()
#define rall(a) (a).rbegin(), (a).rend()

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
template <class T>
using ordered_set = tree<T, null_type, less<T>, rb_tree_tag, 
tree_order_statistics_node_update>;

const int MAX_N = 1e5 + 5;
const ll MOD = 1e9+7;
const int dx[4] = {1, 0, -1, 0}, dy[4] = {0, 1, 0, -1};

void setio(string s="") {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  if (size(s)) {
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
  }
}

#ifdef LOCAL
  #include "debug.h"
#endif

void solve() {
  int n; cin >> n;
  vector<vector<int>> a(n,vector<int>(n));
  for (auto &i : a) {
    for (auto &j : i) {
      cin >> j;
    }
  }
  vector<int> dp(1<<n,INT_MIN);
  for (int i=0; i<n; ++i) dp[1<<i]=a[i][i];
  for (int mask=0; mask<1<<n; ++mask) {
    for (int submask=(mask-1)&mask; submask>0; submask=(submask-1)&mask) {
      int complement=mask^submask;
      cout << bitset<4>(mask) << ' ';
      cout << bitset<4>(submask) << ' ';
      cout << bitset<4>(complement) << ' ';
      int combined_score=0;
      for (int i=0; i<n; ++i) {
        if (!(submask&(1<<i))) continue;
        for (int j=0; j<n; ++j) {
          if (!(complement&(1<<j))) continue;
          combined_score += a[i][j];
        }
      }
      cout << dp[mask] << '\n';
      chmax(dp[mask],max(dp[submask]+dp[complement]+combined_score,dp[submask]+dp[complement]));
    }
  }
  for (int i=0; i<1<<n; ++i) {
    cout << bitset<4>(i) << ' ';
    cout << dp[i] << '\n';
  }
  // cout << dp[(1<<n)-1] << '\n';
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
