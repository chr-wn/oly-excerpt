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
  vector<vector<int>> adj(n+1);
  for (int i=0; i<m; ++i) {
    int a,b; cin >> a >> b;
    adj[a].push_back(b);
    adj[b].push_back(a);
  }
  queue<pair<int,int>> frontier;
  vector<bool> vis(n+1);
  vector<int> from(n+1);
  frontier.push({1,1});
  while (!frontier.empty()) {
    auto &[u,p] = frontier.front(); frontier.pop();
    from[u]=p;
    for (int &v : adj[u]) {
      if (!vis[v]) frontier.push({v,u}), vis[v]=true;
    }
  }
  if (!vis[n]) {
    cout << "IMPOSSIBLE\n";
    return;
  }
  vector<int> ans;
  ans.push_back(n);
  int u=n;
  while (u>1) {
    u=from[u];
    ans.push_back(u);
  }
  cout << ans.size() << '\n';
  for (int i=ans.size()-1; i>=0; --i) cout << ans[i] << ' ';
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
