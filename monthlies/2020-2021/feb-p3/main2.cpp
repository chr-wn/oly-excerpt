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

string b3(ll n) {
  if (n==0) return "0";
  if (n<3) return to_string(n);
  return b3(n/3)+to_string(n%3);
}

void solve() {
  ll q; cin >> q;
  ll dp[42][3][2][2];
  while (q--) {
    memset(dp,0,sizeof(dp));
    ll d10,x10,y10; cin >> d10 >> x10 >> y10;
    string d=b3(d10), x=b3(x10), y=b3(y10);
    reverse(all(d)), reverse(all(x)), reverse(all(y));
    ll n = max({d.size(), x.size(), y.size()})+1;
    while (d.size() < n) d += '0';
    while (x.size() < n) x += '0';
    while (y.size() < n) y += '0';
    // cout << x << y << d << '\n';
    dp[0][1][0][0]=1;
    for (ll i=0; i<n; ++i) {
      for (ll cmp=0; cmp<=2; ++cmp) {
        for (ll xc=0; xc<=1; ++xc) {
          for (ll yc=0; yc<=1; ++yc) {
            for (ll nd=0; nd<=2; ++nd) {
              ll xd=x[i]-'0', yd=y[i]-'0', dd=d[i]-'0';
              ll nxd=(xd+xc+nd)%3, nxc=(xd+xc+nd)/3;
              ll nyd=(yd+yc+nd)%3, nyc=(yd+yc+nd)/3;
              if (nxd%2==nyd%2) {
                ll ncmp=cmp;
                if (nd<dd) ncmp=0;
                if (nd>dd) ncmp=2;
                dp[i+1][ncmp][nxc][nyc]+=dp[i][cmp][xc][yc];
              }
            }
          }
        }
      }
    }
    ll ans=0;
    for (ll cmp=0; cmp<2; ++cmp) {
      for (ll c=0; c<1; ++c) {
        ans += dp[n][cmp][c][c];
      }
    }
    // cout << dp << '\n';
    cout << ans << '\n';
  }
}

signed main() {
  setio();
  ll tc = 1;
  // cin >> tc;
  while (tc--) {
    // cout << "tc 1:\n";
    solve();
  }
}
