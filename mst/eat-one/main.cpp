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

// pasted, haven't learned mods yet
ll power(ll base, ll exp, ll mod) {
  ll res = 1;
  base %= mod;
  while (exp > 0) {
    if (exp % 2 == 1) res = (res * base) % mod;
    base = (base * base) % mod;
    exp /= 2;
  }
  return res;
}

struct DSU {
	vector<ll> e; ll cc; void init(ll N) { e = vector<ll>(N,-1); cc=N; }
	ll get(ll x) { return e[x] < 0 ? x : e[x] = get(e[x]); } 
	bool sameSet(ll a, ll b) { return get(a) == get(b); }
	ll size(ll x) { return -e[get(x)]; }
	bool unite(ll x, ll y) {
		x = get(x), y = get(y); if (x == y) return 0;
		if (e[x] > e[y]) swap(x,y);
		e[x] += e[y]; e[y] = x; --cc; return 1;
	}
};

void solve() {
  ll n,m; cin >> n >> m;
  vector<ll> v(n);
  for (ll &i : v) cin >> i;
  vector<pair<ll,pair<ll,ll>>> edges;
  for (ll i=0; i<n; ++i) {
    for (ll j=i+1; j<n; ++j) {
      edges.push_back({(power(v[i],v[j],m)+power(v[j],v[i],m))%m,{i,j}});
    }
  }
  sort(rall(edges));
  // cout << edges << '\n';
  DSU dsu; dsu.init(n);
  ll ans=0;
  for (auto &[w,p] : edges) {
    auto [a,b]=p;
    if (dsu.cc==1) break;
    if (!dsu.sameSet(a,b)) {
      dsu.unite(a,b);
      // cout << a << ' ' << b << ' ' << w << '\n';
      ans += w;
    }
  }
  cout << ans << '\n';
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
