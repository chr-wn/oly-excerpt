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
  vector<vector<ll>> adj(n);
  for (ll i=0; i<m; ++i) {
    ll a,b; cin >> a >> b;
    adj[--a].push_back(--b);
  }
  vector<vector<ll>> cnt(n,vector<ll>(1<<n));
  // cout << adj << '\n';
  function<void(ll,ll,ll)> dfs = [&](ll u, ll mask, ll c) {
    // cout << u << ' ' << mask << '\n';
    if (mask&(1<<u)) return;
    mask |= (1<<u);
    c%=MOD;
    cnt[u][mask]%=MOD;
    cnt[u][mask]+=c;
    cnt[u][mask]%=MOD;
    for (auto &v : adj[u]) {
      dfs(v,mask,cnt[u][mask]);
    }
  };
  dfs(0,0,1);
  // cout << cnt << '\n';
  cout << cnt[n-1][((1<<n)-1)]%MOD << '\n';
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
