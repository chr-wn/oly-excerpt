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

struct State {
  ll r;
  ll c;
  ll s;
  ll d;
  bool operator<(const State &y) const {
    if (r!=y.r) {
      return r<y.r;
    }
    if (c!=y.c) {
      return c<y.c;
    }
    if (s!=y.s) {
      return s<y.s;
    }
    return d<y.d;
  }
};

void solve() {
  ll n,m; cin >> n >> m;
  vector<vector<ll>> v(n,vector<ll>(m));
  map<State,ll> dist;
  for (auto &i : v) {
    for (auto &j : i) {
      cin >> j;
    }
  }
  // cout << v << '\n';
  queue<pair<State,ll>> q;
  q.push({{0,0,0,0},1});
  while (!q.empty()) {
    auto p=q.front(); q.pop();
    auto x=p.f;
    ll r=x.r, c=x.c, s=x.s, d=x.d;
    if (r<0 || r>=n || c<0 || c>=m) continue;
    // cout << r << ' ' << c << ' ' << s << ' ' << d << '\n';
    if (v[r][c]==0) continue;
    if (v[r][c]==3 && !s) continue;
    if (v[r][c]==4) {
      if (dist[{r,c,s,d}]) continue;
    }
    else {
      bool ok=true;
      for (ll i=0; i<4; ++i) {
        if (dist[{r,c,s,i}]) ok=false;
      }
      if (!ok) continue;
    }
    dist[{r,c,s,d}]=p.s;
    // cout << p.s << '\n';
    if (v[r][c]==4) {
      q.push({{r+dy[d],c+dx[d],0,d},p.s+1});
    }
    else {
      for (ll i=0; i<4; ++i) {
        if (v[r][c]==2) s=1;
        q.push({{r+dy[i],c+dx[i],s,i},p.s+1});
      }
    }
    // if (dist[{1,2,1,3}]) {
    //   cout << "HERE\n";
    //   return;
    // }
  }
  ll ans=1e18;
  for (ll i=0; i<4; ++i) {
    for (ll j=0; j<2; ++j) {
      ll curr_dist=dist[{n-1,m-1,j,i}];
      if (curr_dist>0) chmin(ans,curr_dist); 
    }
  }
  cout << (ans<1e18 ? ans-1 : -1) << '\n';
}

signed main() {
  setio("dream");
  ll tc = 1;
  // cin >> tc;
  while (tc--) {
    // cout << "tc 1:\n";
    solve();
  }
}
