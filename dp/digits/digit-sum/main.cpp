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

int a,b;
int cnt[20][2];
int dp[20][2];
string t;

int solve_dp(int tt) {
  t = to_string(tt);
  memset(cnt, 0, sizeof(cnt));
  memset(dp, 0, sizeof(dp));
  cnt[0][0]=1;
  for (int i=0; i<t.size(); ++i) {
    for (int under=0; under<2; ++under) {
      int d=t[i]-'0';
      for (int nd=0; nd<=9; ++nd) {
        if (!under && nd>d) break;
        int nunder = (under || nd<d);
        cnt[i+1][nunder] += cnt[i][under];
      }
    }
  }
  cout << "ONE";
  cout << tt << '\n';
  for (int i=0; i<=t.size(); ++i) {
    for (int j=0; j<2; ++j) {
      cout << cnt[i][j] << ' ';
    }
    cout << '\n';
  }
  // for (int i=0; i<t.size(); ++i) {
  //   for (int under=0; under<2; ++under) {
  //     int d=t[i-1]-'0';
  //     for (int nd=0; nd<=9; ++nd) {
  //       if (!under && nd>d) break;
  //       int nunder = (under || nd<d);
  //       dp[i+1][nunder] += dp[i][under]+d*cnt[i][under];
  //     }
  //   }
  // }
  return dp[t.size()][0]+dp[t.size()][1];
}

void solve() {
  int a, b; cin >> a >> b;
  cout << solve_dp(b)-solve_dp(a-1) << '\n';
}

signed main() {
  setio();
  int tc = 1;
  cin >> tc;
  while (tc--) {
    // cout << "tc 1:\n";
    solve();
  }
}
