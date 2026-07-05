#include <bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N = 5e2 + 5;

void init(int c, int t){
	return void("rp++");
}

bool edge[N][N];
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v){
	memset(edge, 0, sizeof(edge));
	for(int i=0; i<m; i++) edge[u[i]][v[i]] = 1;
	vector<vector<int>> opr;
	while(1){
		int ma = -1, ms = 0;
		for(int S=0; S<1<<n; S++){
			if(__builtin_popcount(S) != k) continue;
			vector<int> a; int cnt = 0;
			for(int i=0; i<n; i++) if(S >> i & 1) a.push_back(i + 1);
			for(int i=0; i<k; i++) for(int j=i+1; j<k; j++){
				if(edge[a[i]][a[j]]) cnt--; else cnt++;
			}
			if(cnt > ma) ma = cnt, ms = S;
		}
		if(ma == 0) break;
		vector<int> a;
		for(int i=0; i<n; i++) if(ms >> i & 1) a.push_back(i + 1);
		for(int i=0; i<k; i++) for(int j=i+1; j<k; j++) edge[a[i]][a[j]] ^= 1;
		m += ma; opr.push_back(a);
	}
	report(m);
	for(auto a: opr) invert(a);
}
