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
  vector<vector<int>> v(n,vector<int>(n,-1));
  for (int i=0; i<n; ++i) v[i][i]=a[i];
  function<void(int,int)> calc = [&](int l, int r) {
    if (v[l][r]>-1) return;
    int w=(r-l+1)/2;
    calc(l,l+w-1);
    calc(l+w,r);
    v[l][r]=min(v[l][l+w-1],v[l+w][r]);
  };
  for (int i=0; i<n; ++i) {
    int j=1;
    while (i+j-1<n) j*=2;
    j/=2;
    cout << i << ' ' << i+j-1 << '\n';
    calc(i,i+j-1);
    // while (j>0) {
    //   calc(i,i+j-1);
    //   j/=2;
    // }
  }
  cout << v << '\n';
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
