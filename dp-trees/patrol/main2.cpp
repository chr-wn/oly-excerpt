// credit: gpt for diameter finding logic to save time after failing dp for 2 hrs

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MAXN = 1e5+5;

ll n; ll k;
vector<pair<ll, ll>> adj[MAXN];
vector<ll> d;
vector<ll> p;

void dfs(ll u, ll par, ll current_dist) {
  d[u] = current_dist;
  p[u] = par;
  for (auto& edge : adj[u]) {
    ll v = edge.first;
    ll w = edge.second;
    if (v != par) {
      dfs(v, u, current_dist + w);
    }
  }
}

ll get_diameter(ll& start_node) {
  d.assign(n + 1, 0);
  p.assign(n + 1, 0);
  dfs(start_node, 0, 0);

  ll u = 1;
  for (ll i = 1; i <= n; ++i) {
    if (d[i] > d[u]) {
      u = i;
    }
  }

  d.assign(n + 1, 0);
  p.assign(n + 1, 0);
  dfs(u, 0, 0);

  ll v = 1;
  for (ll i = 1; i <= n; ++i) {
    if (d[i] > d[v]) {
      v = i;
    }
  }
  
  start_node = v;
  return d[v];
}


signed main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);
  cin >> n; cin >> k;
  for (ll i = 0; i < n - 1; ++i) {
    ll u, v, w; w=1;
    cin >> u >> v;
    adj[u].push_back({v, w});
    adj[v].push_back({u, w});
  }
  ll start_node = 1;
  ll l1 = get_diameter(start_node);
  ll curr = start_node;
  while (curr != 0) {
    ll par = p[curr];
    if (par != 0) {
      for (auto& edge : adj[curr]) {
        if (edge.first == par) {
          edge.second = 0;
        }
      }
      for (auto& edge : adj[par]) {
        if (edge.first == curr) {
          edge.second = 0;
        }
      }
    }
    curr = par;
  }
  start_node = 1;
  ll l2 = get_diameter(start_node);
  
  if (k==1) {
    cout << 2*(n-1)+1-l1 << '\n';
  }
  else {
    cout << 2*(n-1)+2-l1-l2 << '\n';
  }
  return 0;
}
