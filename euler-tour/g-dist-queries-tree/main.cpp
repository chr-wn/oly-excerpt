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

template<typename T> struct BIT {
	ll N; vector<T> data; // use as 0-indexed, impl 1-indexed
	void init(ll _N) { N = _N; data.resize(N); }
	void add(ll p, T x) { for (++p; p<=N; p+=p&-p) data[p-1]+=x; }
	T sum(ll l, ll r) { return sum(r+1)-sum(l); } // [l,r]
	T sum(ll r) { T s = 0; for(;r;r-=r&-r) s+=data[r-1]; return s; }
	ll lower_bound(T tsum) { // first sum(p)>=tsum
		if (tsum <= 0) return -1;
		ll pos = 0;
		for (ll pw = 1<<25; pw; pw >>= 1) {
			ll npos = pos+pw;
			if (npos <= N && data[npos-1] < tsum)
				pos = npos, tsum -= data[pos-1];
		}
		return pos;
	}
};

template<typename T> struct RMQ {
	ll floor_log2(ll x) { return 31-__builtin_clz(x); }
	vector<T> v; vector<vector<ll>> table;
	ll nmin(ll a, ll b) {
    return v[a]==v[b] ? min(a,b) : (v[a]<v[b]?a:b);
  }
	void init(const vector<T>& _v) {
		v = _v; table = {vector<ll>(v.size())};
		iota(all(table[0]),0);
		for (ll j=1; (1<<j)<=v.size(); ++j) {
			table.push_back(vector<ll>(v.size()-(1<<j)+1));
      for (ll i=0; i<table[j].size(); ++i) {
        table[j][i] = nmin(table[j-1][i], table[j-1][i+(1<<(j-1))]);
      }
		}
	}
	ll index(ll l, ll r) {
		assert(l<=r); ll d=floor_log2(r-l+1);
		return nmin(table[d][l],table[d][r-(1<<d)+1]);
  }
	T query(ll l, ll r) { return v[index(l,r)]; }
};

struct LCA {
	ll N; vector<vector<ll>> adj;
	vector<ll> depth, pos, parent, rev; // rev is for compress
	vector<pair<ll,ll>> euler; RMQ<pair<ll,ll>> r;
	void init(ll _N) { 
    N = _N; adj.resize(N); 
		depth = pos = parent = rev = vector<ll>(N);
  }
	void ae(ll x, ll y) { adj[x].push_back(y), adj[y].push_back(x); }
	void dfs(ll x) {
		pos[x] = euler.size(); euler.emplace_back(depth[x],x); 
    for (auto &y : adj[x]) {
      if (y != parent[x]) {
        depth[y] = depth[parent[y]=x]+1, dfs(y);
        euler.emplace_back(depth[x],x);
      }
    }
	}
	void gen(ll R=0) { parent[R]=R; dfs(R); r.init(euler); }
	ll lca(ll u, ll v) {
		u = pos[u], v = pos[v]; if (u > v) swap(u,v);
		return r.query(u,v).s;
  }
	ll dist(ll u, ll v) {
		return depth[u]+depth[v]-2*depth[lca(u,v)];
  }
	vector<pair<ll,ll>> compress(vector<ll> S) {
		auto cmp = [&](ll a, ll b) { return pos[a] < pos[b]; };
		sort(all(S),cmp); 
    for (ll i=S.size()-2; i>=0; --i) S.push_back(lca(S[i],S[i+1]));
		sort(all(S),cmp); S.erase(unique(all(S)),end(S));
		vector<pair<ll,ll>> ret{{0,S[0]}}; 
    for (ll i=0; i<S.size(); ++i) rev[S[i]] = i;
    for (ll i=1; i<S.size(); ++i) ret.emplace_back(rev[lca(S[i-1],S[i])],S[i]);
		return ret;
	}
};

void solve() {
  ll n; cin >> n;
  vector<vector<pair<ll,ll>>> adj(n);
  map<pair<ll,ll>,ll> edge_to_i;
  LCA lca; lca.init(n);
  vector<pair<ll,ll>> i_to_edge(n-1);
  vector<int> weight(n-1);
  for (ll i=0; i<n-1; ++i) {
    ll a,b,c; cin >> a >> b >> c; --a, --b;
    adj[a].push_back({b,c});
    adj[b].push_back({a,c});
    i_to_edge[i]={a,b};
    edge_to_i[{a,b}]=edge_to_i[{b,a}]=i;
    lca.ae(a,b);
    weight[i]=c;
  }
  lca.gen(0);
  vector<ll> depth(n), parent(n), path {0};
  vector<ll> edge_pos(n-1), subtree_sz(n);
  ll sum=0;
  function<void(ll)> dfs = [&](ll u) {
    path.push_back(sum);
    for (auto &[v,w] : adj[u]) {
      if (v!=parent[u]) {
        parent[v]=u;
        depth[v]=depth[u]+1;
        edge_pos[edge_to_i[{u,v}]]=path.size();
        sum += w;
        dfs(v);
        sum -= w;
        subtree_sz[u]+=subtree_sz[v]+1;
      }
    }
  };
  dfs(0);
  // cout << path << '\n';
  // cout << subtree_sz << '\n';
  BIT<ll> bit; bit.init(path.size());
  for (ll i=1; i<path.size(); ++i) {
    bit.add(i-1,path[i]-path[i-1]);
  }
  // cout << bit.data << '\n';
  ll q; cin >> q;
  while (q--) {
    ll t; cin >> t;
    if (t==1) {
      ll i,w; cin >> i >> w; --i;
      auto [u,v]=i_to_edge[i];
      if (depth[v]<depth[u]) swap(u,v);
      ll l=edge_pos[i];
      ll r=l+subtree_sz[v];
      bit.add(l-1,w-weight[i]);
      bit.add(r,weight[i]-w);
      weight[i]=w;
    }
    if (t==2) {
      ll u,v; cin >> u >> v; --u, --v;
      // if (!(u==1 && v==2)) continue;
      ll ans=0;
      if (u!=0) ans += bit.sum(0,edge_pos[edge_to_i[{u,parent[u]}]]-1);
      // cout << ans << '\n';
      if (v!=0) ans += bit.sum(0,edge_pos[edge_to_i[{v,parent[v]}]]-1);
      // cout << ans << '\n';
      ll llca=lca.lca(u,v);
      if (llca!=0) ans -= 2*bit.sum(0,edge_pos[edge_to_i[{llca,parent[llca]}]]-1);
      // cout << u << ' ' << v << '\n';
      cout << ans << '\n';
    }
  }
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
