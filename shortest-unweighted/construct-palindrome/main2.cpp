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
//     const units T; const time_point<clock> t0; bool stopped = false;
// public:
//     inline Timer(const units interval) :  T(interval), t0(clock::now()) {}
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
    string len;
    vector<bool> vis;
  };
  queue<Poll> q;
  q.push({0,n-1,"",vector<bool>(n)});
  // vector<bool> vis(n);
  ll ans=-1;
  // Timer<steady_clock,nanoseconds> t(nanoseconds(10000));
  while (!q.empty()) {
    Poll p = q.front(); q.pop();
    if (p.a==p.b) {
      ans=2*p.len.size();
      break;
    }
    if (p.vis[p.a]&&p.vis[p.b]) continue;
    // cout << p.a+1 << ' ' << p.b+1 << ' ' << p.len << '\n';
    // if (t.expired()) return;
    // vis[p.a]=vis[p.b]=true;
    p.vis[p.a]=p.vis[p.b]=true;
    for (auto [i,wa] : adj[p.a]) {
      for (auto [j,wb] : adj[p.b]) {
        if (i==p.b || j==p.a) {
          ans=2*p.len.size()+1;
          break;
        }
        if (wa==wb) q.push({i,j,p.len+wa,p.vis});
      }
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
