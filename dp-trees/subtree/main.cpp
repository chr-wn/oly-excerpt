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
ll MOD = 1e9+7;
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
  ll n; cin >> n >> MOD;
  vector<vector<ll>> adj(n);
  for (ll i=0; i<n-1; ++i) {
    ll a,b; cin >> a >> b;
    adj[--a].push_back(--b);
    adj[b].push_back(a);
  }
  vector<ll> f1(n,1),f2(n,1),g1(n,1),g2(n,1);
  /*
  f1 = num of pallings of subtree, x = black
  f2 = num of pallings of subtree, x = white
  g1 = num of pallings outside subtree, x = black
  g2 = num of pallings outside subtree, x = white
  */
  function<void(ll,ll)> dfs1 = [&](ll x, ll p) {
    for (ll &y : adj[x]) {
      if (y==p) continue;
      dfs1(y,x);
      f1[x]*=f1[y]+f2[y];
      f1[x]%=MOD;
      f2[x]*=f2[y];
      f2[x]%=MOD;
    }
  };
  function<void(ll,ll)> dfs2 = [&](ll x, ll p) {
    vector<ll> nadj;
    for (ll i=0; i<adj[x].size(); ++i) {
      if (adj[x][i]!=p) nadj.push_back(adj[x][i]);
    }
    vector<ll> pref(nadj.size()+1,1), suff(nadj.size()+1,1);
    for (ll i=1; i<=nadj.size(); ++i) {
      pref[i]=pref[i-1];
      pref[i]=pref[i-1]*(f1[nadj[i-1]]+f2[nadj[i-1]]);
      pref[i]%=MOD;
    }
    for (ll i=nadj.size()-1; i>=0; --i) {
      suff[i]=suff[i+1]*(f1[nadj[i]]+f2[nadj[i]]);
      suff[i]%=MOD;
    }
    for (ll i=0; i<nadj.size(); ++i) {
      ll y=nadj[i];
      g1[y] = ((g1[x]*pref[i])%MOD)*suff[i+1]+g2[x];
      g1[y]%=MOD;
      g2[y] = g2[x]*(f2[x]/f2[y]);
      g2[y]%=MOD;
      dfs2(y,x);
    }
  };
  dfs1(0,-1);
  dfs2(0,-1);
  for (ll x=0; x<n; ++x) cout << (f1[x]*g1[x])%MOD << '\n';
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
