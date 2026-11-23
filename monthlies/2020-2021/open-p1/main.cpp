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
  if (s.size()) {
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

void solve() {
  ll N; cin >> N;
  vector<ll> b(N);
  for (ll &i : b) cin >> i, --i;
  vector<ll> rightmost(N,-1);
  BIT<ll> bit; bit.init(N);
  ll ans=0;
  for (ll r=0; r<N; ++r) {
    ans += bit.sum(rightmost[b[r]]+1,r-1);
    if (rightmost[b[r]]>-1) {
      bit.add(rightmost[b[r]],-1);
    }
    bit.add(r,+1);
    rightmost[b[r]]=r;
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
