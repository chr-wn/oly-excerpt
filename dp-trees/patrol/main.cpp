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
  ll n,k; cin >> n >> k;
  vector<vector<ll>> adj(n);
  for (ll i=0; i<n-1; ++i) {
    ll a,b; cin >> a >> b; --a, --b;
    adj[a].push_back(b);
    adj[b].push_back(a);
  }
  vector<ll> f(n),f1(n),f2(n),g(n),h(n),h1(n),h2(n),t(n);
  ll ans=0;
  function<void(ll,ll)> dfs1 = [&](ll u, ll p) {
    vector<ll> gs;
    for (ll &v : adj[u]) {
      if (v==p) continue;
      dfs1(v,u);
      chmax(g[u],1+g[v]);
      chmax(f2[u],max(f1[v],f2[v]));
      gs.push_back(g[v]);
    }
    sort(rall(gs));
    if (gs.size()>1) f1[u]=2+gs[0]+gs[1];
    else if (gs.size()==1) f1[u]=1+gs[0];
    f[u]=max(f1[u],f2[u]);
  };
  function<void(ll,ll)> dfs2 = [&](ll u, ll p) {
    vector<ll> gs;
    for (ll &v : adj[u]) {
      if (v==p) continue;
      gs.push_back(g[v]);
    }
    sort(rall(gs));
    ll mx1=(gs.size()>=1 ? gs[0] : -1), mx2=(gs.size()>=2 ? gs[1] : -1);
    for (ll &v : adj[u]) {
      if (v==p) continue;
      h[v]=max(h[u],1+t[u]+(g[v]==mx1 ? mx2 : mx1));
      t[v]=max(1+t[u],2+(g[v]==mx1 ? mx2 : mx1));
      dfs2(v,u);
    }
    chmax(ans,f[u]+h[u]);
    ll sum=0;
    for (ll i=0; i<min(3ll,(ll)gs.size()); ++i) sum+=1+gs[i];
    // if (u==2) cout << sum << '\n';
    chmax(ans,t[u]+sum);
  };
  dfs1(0,-1);
  if (k==1) {
    cout << 2*(n-1)+1-f[0] << '\n';
    return;
  }
  dfs2(0,-1);
  // cout << f << '\n';
  // cout << g << '\n';
  // cout << h << '\n';
  // cout << t << '\n';
  cout << 2*(n-1)+2-ans << '\n';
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
