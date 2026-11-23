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
  ll n,m; cin >> n >> m;
  vector<vector<pair<ll,ll>>> adj(n);
  while (m--) {
    ll a,b,c; cin >> a >> b >> c;
    adj[--a].push_back({--b,c});
  }
  vector<vector<ll>> dist(2,vector<ll>(n,1e18));
  dist[0][0]=dist[1][0]=0;
  struct Pos {
    ll ind;
    ll cost;
    bool used;
  };
  auto cmp = [](Pos a, Pos b) { return a.cost>b.cost; };
  priority_queue<Pos, vector<Pos>, decltype(cmp)> pq(cmp);
  pq.push({0,0,false});
  while (!pq.empty()) {
    Pos p = pq.top(); pq.pop();
    ll curr_cost=dist[p.used][p.ind];
    if (curr_cost!=p.cost) continue;
    for (auto &[v,c] : adj[p.ind]) {
      if (!p.used && curr_cost+c/2<dist[true][v]) {
        dist[true][v]=curr_cost+c/2;
        pq.push({v,dist[true][v],true});
      }
      if (p.cost+c<dist[p.used][v]) {
        dist[p.used][v]=curr_cost+c;
        pq.push({v,dist[p.used][v],p.used});
      }
    }
  }
  cout << dist[1][n-1] << '\n';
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
