/*

# dec-p3 scratch

dijkstras
0/1 bfs
states
dp

simulate?
dist[<r,c>][s][d]
(r,c) -> coordinates
s -> smell or not
d -> from direction 0-3

run bfs from source at 0,0
if out of bounds break
if blue and doesn't smell break
if purple tile:
	if dist>-1 break
else:
	if dist in any direction>-1 break
update dist
if purple:
	advance in same direction
else
	for adjacent tiles:
		advance bfs

*/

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
  bool operator<(const State &y) const {
    if (r!=y.r) {
      return r<y.r;
    }
    if (c!=y.c) {
      return c<y.c;
    }
    return s<y.s;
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
  queue<pair<State,pair<ll,ll>>> q;
  q.push({{0,0,0},{0,1}});
  while (!q.empty()) {
    auto p=q.front(); q.pop();
    auto x=p.f;
    ll r=x.r, c=x.c, s=x.s; ll d=p.s.f;
    if (r<0 || r>=n || c<0 || c>=m) continue;
    // cout << r << ' ' << c << ' ' << s << ' ' << d << '\n';
    if (v[r][c]==0) continue;
    if (v[r][c]==3 && !s) continue;
    bool ok=true;
    if (v[r][c]==4) {
      ll nr=r+dy[d], nc=c+dx[d];
      if (nr<0 || nr>=n || nc<0 || nc>=m || v[nr][nc]==0 || v[nr][nc]==3) {
        ok=false;
      }
      if (ok) {
        q.push({{r+dy[d],c+dx[d],0},{d,p.s.s+1}});
        continue;
      }
    }
    if (v[r][c]==4 || !ok) s=0;
    if (v[r][c]==2) s=1;
    if (dist[{r,c,s}]) continue;
    dist[{r,c,s}]=p.s.s;
    // cout << p.s << '\n';
    for (ll i=0; i<4; ++i) {
      q.push({{r+dy[i],c+dx[i],s},{i,p.s.s+1}});
    }
  }
  ll ans=1e18;
  for (ll j=0; j<2; ++j) {
    ll curr_dist=dist[{n-1,m-1,j}];
    if (curr_dist>0) chmin(ans,curr_dist); 
  }
  cout << (ans<1e18 ? ans-1 : -1) << '\n';
}

signed main() {
  setio("dream");
  // setio();
  ll tc = 1;
  // cin >> tc;
  while (tc--) {
    // cout << "tc 1:\n";
    solve();
  }
}
