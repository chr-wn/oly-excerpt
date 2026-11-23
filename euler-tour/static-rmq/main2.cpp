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
  int n,q; cin >> n >> q;
  vector<int> a(n);
  for (int &i : a) cin >> i;
  vector<map<int,int>> v(n);
  for (int i=0; i<n; ++i) v[i][i]=a[i];
  for (int len=2; len<=n; len*=2) {
    for (int i=0; i+len-1<n; ++i) {
      v[i][i+len-1]=min(v[i][i+len/2-1],v[i+len/2][i+len-1]);
    }
  }
  while (q--) {
    int l,r; cin >> l >> r; --r;
    int k=1;
    while (k*2<(r-l+1)) k*=2;
    cout << min(v[l][l+k-1],v[r-k+1][r]) << '\n';
  }
}

signed main() {
  setio();
  int tc = 1;
  // cin >> tc;
  while (tc--) {
    // cout << "tc 1:\n";
    solve();
  }
}
