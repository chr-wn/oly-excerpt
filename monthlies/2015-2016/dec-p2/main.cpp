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

const int MAX_N = 1e5 + 5;
const ll MOD = 1e9+7;
const int dx[4] = {1, 0, -1, 0}, dy[4] = {0, 1, 0, -1};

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
  int t,a,b; cin >> t >> a >> b;
  vector<int> dp1(t+1),dp2(t+1);
  dp1[0]=1;
  for (int i=0; i<t+1; ++i) {
    if (dp1[i]) {
      if (i+a<t+1) dp1[i+a]=1;
      if (i+b<t+1) dp1[i+b]=1;
      dp2[i/2]=1;
    }
  }
  for (int i=0; i<t+1; ++i) {
    if (dp2[i]) {
      if (i+a<t+1) dp2[i+a]=1;
      if (i+b<t+1) dp2[i+b]=1;
    }
  }
  int i=t;
  while (i>0 && !dp1[i] && !dp2[i]) --i;
  cout << i << '\n';
}

signed main() {
  setio("feast");
  int tc = 1;
  // cin >> tc;
  while (tc--) {
    // cout << "tc 1:\n";
    solve();
  }
}
