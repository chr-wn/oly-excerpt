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
const ll MOD = 1e18+7;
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
  ll n, k; cin >> n >> k;
  vector<ll> b(n);
  for (auto &i : b) cin >> i, --i;
  vector<vector<ll>> s(k,vector<ll>(k));
  for (auto &v : s) {
    string ss; cin >> ss;
    for (ll i=0; i<k; ++i) v[i]=ss[i]-'0';
  }
  // cout << s << '\n';
  vector<vector<ll>> f(n);
  vector<ll> before(k,-1), after(k,1e18);
  for (ll i=0; i<n; ++i) {
    for (ll bb=0; bb<k; ++bb) {
      if (!s[b[i]][bb]) continue;
      if (before[bb]>-1) f[i].push_back(before[bb]);
    }
    before[b[i]]=i;
  }
  for (ll i=n-1; i>=0; --i) {
    for (ll bb=0; bb<k; ++bb) {
      if (!s[b[i]][bb]) continue;
      if (after[bb]<1e18) f[i].push_back(after[bb]);
    }
    after[b[i]]=i;
  }
  for (ll i=0; i<n; ++i) {
    sort(rall(f[i]));
  }
  // cout << "here";
  // cout << s[0][6] << '\n';
  // cout << f << '\n';
  priority_queue<pair<ll,ll>> pq;
  pq.push({0,0});
  vector<ll> dist(n,1e18);
  dist[0]=0;
  vector<bool> vis(n);
  while (!pq.empty()) {
    auto [u,w]=pq.top(); pq.pop();
    if (w>dist[u]) continue;
    // if (vis[u]) continue;
    vis[u]=true;
    for (ll &v : f[u]) {
      if (b[v]==b[n-1]) chmin(dist[n-1],dist[u]+abs(u-(n-1)));
      ll ndist=dist[u]+abs(u-v);
      if (ndist<dist[v]) {
        chmin(dist[v],ndist);
        pq.push({v,ndist});
      }
    }
  }
  cout << (dist[n-1]==1e18 ? -1 : dist[n-1]) << endl;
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
