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
  if (size(s)) {
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
  }
}

#ifdef LOCAL
  #include "debug.h"
#endif

void solve() {
  ll n,m,q; cin >> n >> m >> q;
  ++n;
  vector<vector<ll>> dist(n,vector<ll>(n));
  for (ll i=1; i<n; ++i) {
    for (ll j=1; j<n; ++j) {
      if (i==j) dist[i][j]=0;
      else dist[i][j]=1e18;
    }
  }
  while (m--) {
    ll a,b,c; cin >> a >> b >> c;
    chmin(dist[a][b],c);
    chmin(dist[b][a],c);
  }
  for (ll k=1; k<n; ++k) {
    for (ll i=1; i<n; ++i) {
      for (ll j=1; j<n; ++j) {
        chmin(dist[i][j],dist[i][k]+dist[k][j]);
        chmin(dist[j][i],dist[i][k]+dist[k][j]);
      }
    }
  }
  while (q--) {
    ll a,b; cin >> a >> b;
    cout << (dist[a][b]==1e18 ? -1 : dist[a][b]) << '\n';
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
