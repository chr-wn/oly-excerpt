#include <bits/stdc++.h>

using namespace std;

int main() {
  ios_base::sync_with_stdio(false);
  cin.tie(NULL);

  int k;
  cin >> k;
  // k=79992;

  vector<int> dist(k, 1e9);
  priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;

  for (int i = 1; i <= 9; ++i) {
    int rem = i % k;
    if (dist[rem] > i) {
      dist[rem] = i;
      pq.push({i, rem});
    }
  }

  while (!pq.empty()) {
    auto [s, u] = pq.top();
    pq.pop();
    
    // cout << s << ' ' << u << '\n';

    if (u == 0) {
      cout << s << endl;
      return 0;
    }

    if (s > dist[u]) {
      continue;
    }

    for (int i = 0; i <= 9; ++i) {
      int v = (u * 10 + i) % k;
      if (dist[v] > s + i) {
        dist[v] = s + i;
        pq.push({dist[v], v});
      }
    }
  }

  return 0;
}
