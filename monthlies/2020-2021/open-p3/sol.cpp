#include <bits/stdc++.h>
// ... (modular arithmetic struct mi and geometry helpers)

// dp[i][j][k] is a vector. dp[i][j][k][c] is the # of ways.
vector<mi> dp[100][100][100]; 
// ...

int main() {
    // 1. Read input
	cin >> N; points.resize(N); 
	for (P& p: points) cin >> p.f >> p.s;

    // 2. Generate all N-choose-3 triangles
	vector<Tri> triangles;
	for (int i = 0; i < N; ++i)
		for (int j = i+1; j < N; ++j)
			for (int k = j+1; k < N; ++k)
				triangles.push_back({i,j,k});
    
    // 3. Sort triangles by area to establish DP order
	sort(begin(triangles),end(triangles),[&](Tri a, Tri b) {
		return area(a) < area(b); });

	mi ans = 0;
	for (Tri& t: triangles) { // For each triangle T
        // 4. Find all points inside T and all possible larger triangles `nex`
		int tot_inside = 0;
		vector<Tri> nex;
		for (int i = 0; i < N; ++i) { // Check every point
			if (inside(t,i)) ++tot_inside;
			else {
				for (int j = 0; j < 3; ++j) {
					Tri new_t = t; new_t[j] = i;
					sort(begin(new_t),end(new_t)); // Canonical representation
					if (inside(new_t,t[j])) // Check for valid expansion
						nex.push_back(new_t);
				}
			}
		}
		tot_inside -= 3; // Exclude the 3 vertices of T

        // 5. DP Calculation for triangle t
		dp[t[0]][t[1]][t[2]].resize(1+tot_inside);
		dp[t[0]][t[1]][t[2]][0] = 1; // Base case
		for (int i = 0; i <= tot_inside; ++i) { // For each number of placed interior points
			mi v = dp[t[0]][t[1]][t[2]][i];
			if (v.v == 0) continue;

			// Transition 1: Add an interior point
			if (i < tot_inside)
        // (# of unused interior pts) * (# of current state)
				ad(dp[t[0]][t[1]][t[2]], 1+i, (tot_inside-i)*v); 
			
			// Transition 2: Add an exterior point
			for (Tri u: nex)
				ad(dp[u[0]][u[1]][u[2]], 1+i, v);
		}
        
        // 6. If T can be a final convex hull, add its ways to the answer
		if (tot_inside == N-3) 
			ans += dp[t[0]][t[1]][t[2]][tot_inside];
	}
    
    // 7. Multiply by 6 for permutations of the first 3 points
	cout << (6*ans).v << "\n";
}
