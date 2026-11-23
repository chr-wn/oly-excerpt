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

ll dp[20][50][2][2];
string num;

ll solve_dp(ll t1, ll t2) {
  memset(dp,0,sizeof(dp));
  for (ll i=num.size(); i>=0; --i) {
    for (ll k=0; k<50; ++k) {
      for (ll under=0; under<2; ++under) {
        for (ll started=0; started<2; ++started) {
          if (i==num.size()) {
            if (!started) continue;
            if (t2==-1) dp[i][k][under][started]=(k>=20);
            else dp[i][k][under][started]=(k==20);
            continue;
          }
          ll td=num[i]-'0';
          for (ll nd=0; nd<=9; ++nd) {
            if (!under && nd>td) break;
            ll ns=(started || nd>0);
            ll nu=(under || nd<td);
            if (ns && t2>-1 && nd!=t1 && nd!=t2) continue;
            ll nk=k;
            if (ns) nk+=(nd==t1 ? +1 : -1);
            dp[i][k][under][started] += dp[i+1][nk][nu][ns];
          }
        }
      }
    }
  }
  return dp[0][20][0][0];
}

ll count(ll a) {
  num=to_string(a);
  ll ans=0;
  for (ll d=0; d<=9; ++d) {
    ans += solve_dp(d,-1);
  }
  ll overlap=0;
  for (ll i=0; i<=9; ++i) {
    for (ll j=i+1; j<=9; ++j) {
      overlap += solve_dp(i,j);
    }
  }
  return ans-overlap;
}

void solve() {
  ll x,y; cin >> x >> y;
  cout << count(y)-count(x-1) << '\n';
}

signed main() {
  setio("odometer");
  ll tc = 1;
  // cin >> tc;
  while (tc--) {
    // cout << "tc 1:\n";
    solve();
  }
}
