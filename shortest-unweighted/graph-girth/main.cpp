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
  int n,m; cin >> n >> m;
  vector<vector<int>> adj(n);
  while (m--) {
    int a,b; cin >> a >> b;
    adj[--a].push_back(--b);
    adj[b].push_back(a);
  }
  vector<int> vis(n), d(n,-1e9);
  int ans=1e9;
  function<void(int,int,int)> dfs = [&](int u, int p, int w) {
    cout << u << ' ' << p << ' ' << w << '\n';
    if (vis[u]) {
      chmin(ans,w+d[u]-2*abs(w-d[u]));
      cout << ans << '\n';
      return;
    }
    vis[u]=true;
    d[u]=w;
    for (auto &v : adj[u]) {
      if (v!=p) dfs(v,u,w+1);
    }
  };
  dfs(0,-1,0);
  cout << ans << '\n';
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
