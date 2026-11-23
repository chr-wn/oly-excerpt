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

ll calc(ll w, ll mx) {
  return w-mx/2-(mx%2==1);
}

void solve() {
  ll n,m; cin >> n >> m;
  vector<vector<pair<ll,ll>>> adj(n);
  while (m--) {
    ll a,b,c; cin >> a >> b >> c;
    adj[--a].push_back({--b,c});
  }
  priority_queue<pair<ll,ll>> pq;
  pq.push({0,0});
  vector<ll> dist(n,1e18), mx(n,0);
  dist[0]=0;
  while (!pq.empty()) {
    auto [w,u] = pq.top(); pq.pop();
    // cout << -w << ' ' << u << '\n';
    if (calc(dist[u],mx[u])!=-w) continue;
    for (auto &[v,c] : adj[u]) {
      if (calc(dist[v],mx[v])<calc(dist[u]+c,max(mx[u],c))) continue;
      if (calc(dist[v],mx[v])==calc(dist[u]+c,max(mx[u],c))) {
        if (dist[v]<=dist[u]+c) continue;
      }
      mx[v]=max(mx[u],c);
      dist[v]=dist[u]+c;
      pq.push({-calc(dist[v],mx[v]),v});
    }
  }
  // cout << dist << '\n';
  // cout << mx << '\n';
  cout << calc(dist[n-1],mx[n-1]) << '\n';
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
