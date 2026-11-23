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
  ll n; cin >> n;
  vector<ll> dist(n,1e9); // dist[i]=w means residue class i has min digit sum w
  ll s=0;
  ll nn=n;
  for (; nn>0; nn/=10) s+=(nn%10);
  deque<pair<ll,ll>> q;
  dist[1]=1;
  q.push_front({1,1});
  while (!q.empty()) {
    auto [sum_of_digits,residue]=q.front(); q.pop_front();
    if (dist[residue]!=sum_of_digits) continue;
    for (ll d=0; d<=1; ++d) {
      ll nx=(residue*10+d)%n, nw=sum_of_digits+d;
      if (dist[nx]>nw) {
        dist[nx]=nw;
        if (d==0) {
          q.push_front({nw,nx});
        }
        else {
          q.push_back({nw,nx});
        }
      }
    }
  }
  cout << dist[0] << '\n';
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
