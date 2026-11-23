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
  vector<int> from(n), dist(n);
  int d=1, maxd=-1;
  int maxu=-1;
  vector<int> which(n); int i=0;
  function<void(int,int)> dfs = [&](int u, int p) {
    from[u]=p;
    which[u]=i;
    dist[u]=d;
    if (d>maxd) {
      maxd=d;
      maxu=u;
    }
    for (int &v : adj[u]) {
      if (v!=p) {
        ++d;
        dfs(v,u);
        --d;
      }
    }
  };
  dfs(0,-1);
  int a=maxu;
  maxu=-1; maxd=-1; from[a]=a;
  dfs(a,-1);
  int b=maxu;
  vector<int> path;
  while (b!=a) {
    path.push_back(b);
    b=from[b];
  }
  path.push_back(b);
  int root=path[path.size()/2];
  vector<int> lens;
  for (i=0; i<adj[root].size(); ++i) {
    maxu=-1; maxd=-1; d=1;
    dfs(adj[root][i],root);
    lens.push_back(maxd);
  }
  if (lens.empty()) {
    cout << "0\n";
    return;
  }
  int maxi=0;
  for (int i=0; i<lens.size(); ++i) {
     if (lens[i]>lens[maxi]) maxi=i;
  }
  int maxj=(maxi+1)%lens.size();
  for (int j=0; j<lens.size(); ++j) {
    if (j==maxi) continue;
    if (lens[j]>lens[maxj]) maxj=j;
  }
  dist[root]=0;
  which[root]=-1;
  for (int u=0; u<n; ++u) {
    cout << dist[u] + (which[u]==maxi ? (maxj==maxi ? 0 : lens[maxj]) : lens[maxi]);
    if (u+1<n) cout << ' ';
  }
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
