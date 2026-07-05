//SN-0067 齐君豪 西安市含光中学
#include <bits/stdc++.h>
#include "perm.h"
using namespace std;
typedef long long ll;

const int N = 30010;

int n, p[N], b[N], answer[N];

int query(int l, int r) {
	for(int i = 0; i < n; i++)
		b[i] = false;
	for(int i = l; i <= r; i++)
		b[p[i]] = true;
	for(int i = 0; i < n; i++)
		if(!b[i])
			return i;
}

void init(int c, int t) {
	scanf("%d%d", &c, &t);
	while(t--) {
		scanf("%d", &n);
		for(int i = 0; i < n; i++)
			scanf("%d", &p[i]);
		vector<int> ans = perm(n);
		for(auto x : ans)
			printf("%d ", x);
		printf("\n");
	}
}

vector<int> perm(int n) {
	for(int i = 0; i < n; i++) {
		int L = 0, R = n - 1;
		while(true) {
			int M = L + R >> 1;
			int ans1 = query(L, M);
			int ans2 = query(M, R);
			if(ans1 > i)
				R = M;
			if(ans2 > i)
				L = M;
			if(L == R) break;
		} 
		answer[L] = i;
	}
	vector<int> num;
	for(int i = 0; i < n; i++)
		num.push_back(answer[i]);
	return num;
}
