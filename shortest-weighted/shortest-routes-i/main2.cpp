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

template<class C, bool directed> struct Dijkstra {
	int SZ; vector<C> dist; 
	vector<vector<pair<int,C>>> adj;
	void init(int _SZ) { SZ = _SZ; adj.clear(); adj.resize(SZ); }
	void ae(int u, int v, C cost) {
		adj[u].push_back({v,cost}); if (!directed) adj[v].push_back({u,cost}); }
	void gen(int st) {
		dist.assign(SZ,numeric_limits<C>::max());
		using T = pair<C,int>; priority_queue<T> pq; 
		auto ad = [&](int a, C b) {
			if (dist[a] <= b) return;
			pq.push({dist[a]=b,a});
		}; ad(st,0);
		while (pq.size()) {
			T x = pq.top(); pq.pop(); if (dist[x.s] < x.f) continue;
			for (auto &y : adj[x.s]) ad(y.f,x.f+y.s);
		}
	}
};

void solve() {
  ll n,m; cin >> n >> m;
  Dijkstra<int,1> djk;
  djk.init(n);
  while (m--) {
    ll a,b,w; cin >> a >> b >> w;
    djk.ae(--a,--b,w);
  }
  djk.gen(0);
  for (auto &i : djk.dist) cout << i << ' ';
  cout << '\n';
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
