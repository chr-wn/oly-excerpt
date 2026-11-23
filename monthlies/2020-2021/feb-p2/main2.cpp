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
  if (s.size()) {
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
  }
}

#ifdef LOCAL
  #include "debug.h"
#endif

void solve() {
  int n; cin >> n;
  vector<int> v(n);
  for (int &i: v) cin >> i, --i;
  v.push_back(-1);
  v.push_back(-1);
  vector<vector<int>> dp(n+2, vector<int>(n+2));
  vector<vector<int>> base(n+2, vector<int>(n+2));
  for (int i=0; i<=n; ++i) {
    for (int l=0; l+i<n; ++l) {
      int r=l+i;
      if (l==r) base[l][r]=v[l];
      dp[l][r]=1+dp[l+1][r];
      if (l+1<=r) base[l][r]=base[l+1][r];
      if (v[l]==v[l+1] && l+1<=r) {
        chmin(dp[l][r],dp[l+1][r]);
      }
      vector<int> seen(n);
      for (int k=l+1; k<=r; ++k) {
        if (v[l]==v[k]) {
          chmin(dp[l][r],!seen[v[k]]+dp[l+1][k-1]+dp[k+1][r]);
        }
        seen[v[k]]=true;
      }
    }
  }
  cout << v << "\n\n";
  for (int i=0; i<n; ++i) {
    cout << dp[i] << '\n';
  }
  cout << dp[0][n-1] << '\n';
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
