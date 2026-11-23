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

const ll MAX_N = 1e5 + 5;
const ll MOD = 1e9+7;
const ll dx[4] = {1, 0, -1, 0}, dy[4] = {0, 1, 0, -1};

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

ll a,b;
ll cnt[20][2][2];
ll dp[20][2][2];
string top, bottom;

ll solve_dp(ll tt) {
  top = to_string(a);
  bottom = to_string(b);
  while (bottom.size()<top.size()) bottom = '0'+bottom;
  // cout << bottom << ' ' << top << '\n';
  memset(cnt, 0, sizeof(cnt));
  memset(dp, 0, sizeof(dp));
  cnt[0][0][0]=1;
  for (ll i=0; i<top.size(); ++i) {
    for (ll under=0; under<2; ++under) {
      for (ll over=0; over<2; ++over) {
        ll topd=top[i]-'0';
        ll bottomd=bottom[i]-'0';
        for (ll nd=0; nd<=9; ++nd) {
          if (!over && nd<bottomd) continue;
          if (!under && nd>topd) break;
          ll nunder = (under || nd<topd);
          ll nover = (over || nd>bottomd);
          cnt[i+1][nunder][nover] += cnt[i][under][over];
        }
      }
    }
  }
  // for (ll i=0; i<=top.size(); ++i) {
  //   cout << cnt[i] << '\n';
  // }
  for (ll i=0; i<top.size(); ++i) {
    for (ll under=0; under<2; ++under) {
      for (ll over=0; over<2; ++over) {
        ll topd=top[i]-'0';
        ll bottomd=bottom[i]-'0';
        for (ll nd=0; nd<=9; ++nd) {
          if (!over && nd<bottomd) continue;
          if (!under && nd>topd) break;
          ll nunder = (under || nd<topd);
          ll nover = (over || nd>bottomd);
          dp[i+1][nunder][nover] += dp[i][under][over]+nd*cnt[i][under][over];
        }
      }
    }
  }
  // for (ll i=0; i<=top.size(); ++i) {
  //   cout << dp[i] << '\n';
  // }
  ll ans=0;
  for (ll i=0; i<2; ++i) 
    for (ll j=0; j<2; ++j)
      ans += dp[top.size()][i][j];
  return ans;
}

void solve() {
  cin >> b >> a;
  cout << solve_dp(-1) << '\n';
}

signed main() {
  setio();
  ll tc = 1;
  cin >> tc;
  while (tc--) {
    // cout << "tc 1:\n";
    solve();
  }
}
