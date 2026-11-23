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

template<typename T> struct BIT {
	int N; vector<T> data; // use as 0-indexed, impl 1-indexed
	void init(int _N) { N = _N; data.resize(N); }
	void add(int p, T x) { for (++p; p<=N; p+=p&-p) data[p-1]+=x; }
	T sum(int l, int r) { return sum(r+1)-sum(l); } // [l,r]
	T sum(int r) { T s = 0; for(;r;r-=r&-r) s+=data[r-1]; return s; }
	int lower_bound(T tsum) { // first sum(p)>=tsum
		if (tsum <= 0) return -1;
		int pos = 0;
		for (int pw = 1<<25; pw; pw >>= 1) {
			int npos = pos+pw;
			if (npos <= N && data[npos-1] < tsum)
				pos = npos, tsum -= data[pos-1];
		}
		return pos;
	}
};

void solve() {
  int n,q; cin >> n >> q;
  vector<int> v(n);
  for (int &i : v) cin >> i;
  vector<pair<pair<int,int>,int>> queries(q);
  for (int i=0; i<q; ++i) {
    auto &p = queries[i];
    cin >> p.f.s >> p.f.f, --p.f.s, --p.f.f;
    p.s=i;
  }
  sort(all(queries));
  map<int,int> rightmost_ind;
  BIT<int> is_rightmost; is_rightmost.init(n); 
  int currb=0;
  vector<pair<int,int>> ans;
  for (auto &[p,i] : queries) {
    auto &[b,a]=p;
    for (;currb<=b;++currb) {
      if (rightmost_ind.count(v[currb])) {
        is_rightmost.add(rightmost_ind[v[currb]],-1);
      }
      is_rightmost.add(currb,1);
      rightmost_ind[v[currb]]=currb;
    }
    ans.push_back({i,is_rightmost.sum(a,b)});
  }
  sort(all(ans));
  for (auto &p : ans) cout << p.s << '\n';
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
