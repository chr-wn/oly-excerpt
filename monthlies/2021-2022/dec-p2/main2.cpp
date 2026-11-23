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

#define FOR(i,a,b) for (ll i = (a); i < (b); ++i)
#define F0R(i,a) FOR(i,0,a)
#define ROF(i,a,b) for (ll i = (b)-1; i >= (a); --i)
#define R0F(i,a) ROF(i,0,a)
#define rep(a) F0R(_,a)
#define each(a,x) for (auto& a: x)

template<typename T> using P=pair<T,T>;
template<class T> using V=vector<T>;
#define f first
#define s second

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
  V<ll> v(N);
  each(i,v) cin >> i;
  set<ll> seen {0,N+1};
  map<ll,ll> isHI; isHI[0]=false;
  V<ll> pref(N+1);
  F0R(ind,N) {
    ll i=v[ind];
    auto up=seen.lower_bound(i);
    int r=*up, l=*(--up);
    if (isHI[l]) {
      pref[i]++, pref[r]--;
    }
    isHI[l]=true;
    isHI[i]=false;
    seen.insert(i);
  }
  ll ans=0;
  each(i, pref) {
    ans += i;
    cout << ans << '\n';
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
