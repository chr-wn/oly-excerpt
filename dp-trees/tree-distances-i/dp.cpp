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
  if (size(s)) {
    freopen((s+".in").c_str(),"r",stdin);
    freopen((s+".out").c_str(),"w",stdout);
  }
}

#ifdef LOCAL
  #include "debug.h"
#endif

void solve() {
  int n; cin >> n;
  vector<vector<int>> adj(n);
  for (int i=0; i<n-1; ++i) {
    int a,b; cin >> a >> b; --a, --b;
    adj[a].push_back(b);
    adj[b].push_back(a);
  }
  vector<int> f(n,0), g(n,-1e9), h(n,-1e9), best(n), d(n);
  function<void(int,int)> dfs1 = [&](int u, int p) {
    for (int &v : adj[u]) {
      if (v==p) continue;
      d[v]=d[u]+1;
      dfs1(v,u);
      if (f[v]+1>f[u]) {
        f[u]=f[v]+1;
        best[u]=v;
      }
    }
    for (int &v : adj[u]) {
      if (v!=p && v!=best[u] && f[v]+1>h[u]) {
        h[u]=f[v]+1;
      }
    }
  };
  vector<int> ans(n);
  g[0]=0;
  function<void(int,int)> dfs2 = [&](int u, int p) {
    for (int &v : adj[u]) {
      if (v==p) continue;
      int ng=max(g[u],(v==best[u] ? h[u] : f[u]))+1;
      if (ng>g[v]) g[v]=ng;
      dfs2(v,u);
    }
    ans[u]=max(f[u],g[u]);
  };
  dfs1(0,-1);
  dfs2(0,-1);
  for (int &i : ans) cout << i << ' ';
  cout << '\n';
}

signed main() {
  setio();
  int tc = 1;
  // cin >> tc;
  while (tc--) {
    // cout << "tc 1:\n";
    solve();
  }
}
