#include <algorithm>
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
  vector<vector<pair<ll,ll>>> adj(n);
  while (m--) {
    ll a,b,c; cin >> a >> b >> c;
    adj[--a].push_back({--b,c});
  }
  vector<ll> min_dist(n,1e18), min_cnt(n,1e18), min_len(n,1e18), max_len(n,-1);
  struct Edge {
    ll to;
    ll min_dist;
    ll min_cnt;
    ll min_len;
    ll max_len;
    bool operator()(const Edge &a, const Edge &b) const {
      return a.min_dist>b.min_dist;
    }
  };
  priority_queue<Edge,vector<Edge>,Edge> pq;
  min_dist[0]=min_len[0]=max_len[0]=0;
  min_cnt[0]=1;
  pq.push({0,0,1,0,0});
  while (!pq.empty()) {
    Edge edge = pq.top(); pq.pop();
    if (
      min_dist[edge.to]!=edge.min_dist ||
      min_cnt[edge.to]!=edge.min_cnt || 
      min_len[edge.to]!=edge.min_len || 
      max_len[edge.to]!=edge.max_len
    )
      continue;
    // cout << edge.to << ' ' << edge.min_dist << ' ' << '\n';
    for (auto [v,w] : adj[edge.to]) {
      ll ndist=edge.min_dist+w;
      if (ndist>min_dist[v]) continue;
      if (ndist<min_dist[v]) {
        min_dist[v]=ndist;
        min_cnt[v]=edge.min_cnt;
        min_len[v]=edge.min_len+1;
        max_len[v]=edge.max_len+1;
      }
      else if (ndist==min_dist[v]) {
        min_cnt[v]+=edge.min_cnt, min_cnt[v]%=MOD;
        chmin(min_len[v],edge.min_len+1);
        chmax(max_len[v],edge.max_len+1);
      }
      pq.push({v,ndist,min_cnt[v],min_len[v],max_len[v]});
    }
  }
  cout << min_dist[n-1] << ' ' << min_cnt[n-1] << ' ' << min_len[n-1] << ' ' << max_len[n-1] << '\n';
  // cout << min_dist << '\n';
  // cout << min_cnt << '\n';
  // cout << min_len << '\n';
  // cout << max_len << '\n';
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
