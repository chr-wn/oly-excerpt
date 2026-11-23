#include<bits/stdc++.h>
#include <limits>
using namespace std;
using ll = long long;
#define f first
#define s second
#define chmin(x,y) x = min(x,y)

template<class C, bool directed> struct Dijkstra {
	ll SZ; vector<C> dist; 
	vector<vector<pair<ll,C>>> adj;
	void init(ll _SZ) { SZ = _SZ; adj.clear(); adj.resize(SZ); }
	void ae(ll u, ll v, C cost) {
		adj[u].push_back({v,cost}); if (!directed) adj[v].push_back({u,cost}); }
	void gen(ll st) {
		dist.assign(SZ,numeric_limits<C>::max());
		using T = pair<C,ll>; priority_queue<T,vector<T>,greater<T>> pq; 
		auto ad = [&](ll a, C b) {
			if (dist[a] <= b) return;
			pq.push({dist[a] = b,a});
		}; ad(st,0);
		while (pq.size()) {
			T x = pq.top(); pq.pop(); if (dist[x.s] < x.f) continue;
			for (auto &y : adj[x.s]) ad(y.f,x.f+y.s);
		}
	}
};

signed main() {
  ll n,m; cin >> n >> m;
  Dijkstra<ll,true> d0,dn;
  d0.init(n), dn.init(n);
  struct Edge { ll s; ll t; ll cost; };
  vector<Edge> edges(m);
  for (auto &e : edges) {
    cin >> e.s >> e.t >> e.cost; --e.s, --e.t;
    d0.ae(e.s,e.t,e.cost);
    dn.ae(e.t,e.s,e.cost);
  }
  d0.gen(0);
  dn.gen(n-1);
  ll ans=1e18;
  for (auto &e : edges) {
    if (d0.dist[e.s]==numeric_limits<ll>::max() || dn.dist[e.t]==numeric_limits<ll>::max()) continue;
    chmin(ans,d0.dist[e.s]+e.cost/2+dn.dist[e.t]);
  }
  cout << ans << '\n';
}
