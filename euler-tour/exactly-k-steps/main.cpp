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
  int max_d=-1, max_u=-1;
  function<void(int,int,int)> dfs = [&](int u, int p, int d) {
    if (d>max_d) {
      max_u=u;
      max_d=d;
    }
    for (int &v : adj[u]) {
      if (v!=p) dfs(v,u,d+1);
    }
  };
  dfs(0,-1,0);
  max_d=-1;
  int l=max_u;
  dfs(l,-1,0);
  int r=max_u;
  int q; cin >> q;
  vector<vector<pair<int,int>>> queries(n);
  for (int i=0; i<q; ++i) {
    int u,k; cin >> u >> k; --u;
    queries[u].push_back({k,i});
  }
  vector<int> s;
  vector<int> ans(q,-1);
  function<void(int,int)> dfs2 = [&](int u, int p) {
    int depth=s.size();
    s.push_back(u);
    for (auto &[k,i] : queries[u]) {
      if (ans[i]==-1 && depth-k>=0) ans[i]=s[depth-k]+1;
    }
    for (int &v : adj[u]) {
      if (v!=p) dfs2(v,u);
    }
    s.pop_back();
  };
  dfs2(l,-1);
  s = vector<int>();
  dfs2(r,-1);
  for (int &i : ans) cout << i << '\n';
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
