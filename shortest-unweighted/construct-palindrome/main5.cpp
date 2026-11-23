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

// using namespace chrono;
// template<class clock, class units = milliseconds>
// class Timer {
//     const units T; const time_poll<clock> t0; bool stopped = false;
// public:
//     inline Timer(const units llerval) :  T(llerval), t0(clock::now()) {}
//     inline units elapsed_time() const { return duration_cast<units>(clock::now()-t0); }
//     inline bool expired() { return stopped ? true: elapsed_time() < T ? false: (stopped = true); } };

void solve() {
  ll n,m; cin >> n >> m;
  vector<vector<pair<ll,char>>> adj(n);
  while (m--) {
    ll a,b; cin >> a >> b;
    char c; cin >> c;
    adj[--a].push_back({--b,c});
    adj[b].push_back({a,c});
  }
  struct Poll {
    ll a;
    ll b;
    ll afrom;
    ll bfrom;
    ll len;
  };
  queue<Poll> q;
  q.push({0,n-1,-1,-1,0});
  vector<map<ll,bool>> vis(n);
  ll ans=1e18;
  while (!q.empty()) {
    Poll p = q.front(); q.pop();
    if (p.afrom==p.b || p.bfrom==p.a) {
      chmin(ans,2*p.len-1);
    }
    if (p.a==p.b) {
      chmin(ans,2*p.len);
    }
    if (vis[p.a][p.b]) continue;
    vis[p.a][p.b]=true;
    for (auto [i,wa] : adj[p.a]) {
      for (auto [j,wb] : adj[p.b]) {
        if (wa==wb) {
          q.push({i,j,p.a,p.b,p.len+1});
        }
      }
    }
  }
  cout << (ans==1e18 ? -1 : ans) << '\n';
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
