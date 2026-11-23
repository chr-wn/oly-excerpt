#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using ld = long double;

#define f first
#define s second
#define mod(a, b) (((a) % (b) + (b)) % (b))
#define chmax(x, y) x = max(x, y)
#define chmin(x, y) x = min(x, y)
#define all(a) (a).begin(), (a).end()
#define rall(a) (a).rbegin(), (a).rend()

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
template <class T>
using ordered_set =
    tree<T, null_type, less<T>, rb_tree_tag, tree_order_statistics_node_update>;

const int MAX_N = 1e5 + 5;
const ll MOD = 1e9 + 7;
const int dx[4] = {1, 0, -1, 0}, dy[4] = {0, 1, 0, -1};

void setio(string s = "") {
  ios::sync_with_stdio(false);
  cin.tie(nullptr);
  if (size(s)) {
    freopen((s + ".in").c_str(), "r", stdin);
    freopen((s + ".out").c_str(), "w", stdout);
  }
}

#ifdef LOCAL
#include "debug.h"
#endif

void solve() {
  string s;
  cin >> s;
  set<char> t_set(s.begin(), s.end());
  string t(t_set.begin(), t_set.end());

  // mp = char to index in t
  map<char, int> mp;
  for (int i = 0; i < t.length(); ++i) {
    mp[t[i]] = i;
  }

  // n = length of s
  int n = s.length();
  // m = number of diff chars
  int m = t.length();

  // v is map (size m²) where v[a][b]=# of times “ab” occurs in s
  vector<vector<int>> v(m, vector<int>(m, 0));
  for (int i = 0; i < n - 1; ++i) {
    v[mp[s[i]]][mp[s[i + 1]]]++;
  }

  // dp is vec of ints with size 1«m
  vector<int> dp(1 << m, 1e9);
  // best is vec of strings which contains optimal alphabet for each 1«m masks
  vector<string> best(1 << m);

  // dp[0]=0
  dp[0] = 1;
  // best[0]=””
  best[0] = "";

  // cout << v[mp['e']][mp['e']] << '\n';

  // for mask in dp,
  for (int mask = 0; mask < (1 << m); ++mask) {
    if (dp[mask] == 1e9) {
      continue;
    }
    // for every char c not in mask
    for (int i = 0; i < m; ++i) {
      if (!(mask & (1 << i))) {
        // let pref[i]=change in cost if c is inserted right before i
        string curr_s = best[mask];
        vector<int> pref(curr_s.length() + 2, 0);

        // for every index j=0, j<curr_s.size()
        for (int j = 0; j < curr_s.length(); ++j) {
          int char_in_s_idx = mp[curr_s[j]];
          // inserting c before i would add v[curr_s[i]][c]
          // inserting c right before i+1 or later would add v[c][curr_s[i]]
          // this means set pref[0]+= v[curr_s[i]][c]
          pref[0] += v[char_in_s_idx][i];
          // pref[i+1]+=v[c][curr_s[i]]-v[curr_s[i]][c]
          pref[j + 1] += v[i][char_in_s_idx] - v[char_in_s_idx][i];
        }

        pref[0]+=v[i][i];

        // cost=0
        int cost = 0;
        // int min_cost=1e9
        int min_cost = 1e9;
        // int min_ind=-1
        int min_ind = -1;

        // for every index j=0, j<=best[mask].size()
        for (int j = 0; j <= curr_s.length(); ++j) {
          // cost += pref[i]
          cost += pref[j];
          // if min_cost>cost
          if (min_cost > cost) {
            // min_cost=cost
            min_cost = cost;
            // min_ind=i
            min_ind = j;
          }
        }

        // int nmask = mask|(1«m) -> Corrected to use current char index i
        int nmask = mask | (1 << i);
        // int ncost=dp[mask]+min_cost
        int ncost = dp[mask] + min_cost;

        // if (dp[nmask]>ncost)
        if (dp[nmask] > ncost) {
          // dp[nmask]=dp[mask]+min_cost
          dp[nmask] = ncost;
          // best[nmask]=curr_s.insert(min_ind,1,c)
          string new_best_s = curr_s;
          new_best_s.insert(min_ind, 1, t[i]);
          best[nmask] = new_best_s;
        }
      }
    }
  }

  // cout « dp[(1«m)-1] « ‘\n’
  cout << dp[(1 << m) - 1] << '\n';
  // cout << dp << '\n';
  // cout << best << '\n';
  // cout << best[(1<<m)-1] << '\n';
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
