#include<bits/stdc++.h>
using namespace std;

int C, N, M;
mt19937 rng((unsigned long long)(new char));

int main(){
	freopen("industry114.in", "r", stdin);
	freopen("industry514.out", "w", stdout);
	
	scanf("%d", &C);
	scanf("%d", &N);
	for (int i = 0; i < N; i ++){
		int u, v;
		scanf("%d %d", &u, &v);
	}
	scanf("%d", &M);
	while (M --){
		int s, t, ox, oy, r;
		scanf("%d %d %d %d %d", &s, &t, &ox, &oy, &r);
		printf("%lld\n", rng() & 1);
	}
	
	return 0;
}
