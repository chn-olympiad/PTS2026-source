#include"starmap.h"
#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N = 8,M = 9;
mt19937 rnd(time(0));
int n,num[M][M],cnt;
bitset<N * N> x[N * N],pre[N * N];
void insert(bitset<N * N> t){
	for(int i = cnt - 1;~i;i--){
		if(t[i]){
			if(x[i].count())t ^= x[i];
			else return x[i] = t,void();
		}
	}
}
int calc(bitset<N * N> a){
	int ans = 0;
	int qwq = 1e4;
	while(qwq--){
		shuffle(x,x + cnt,rnd);
		pre[0] = x[0];
		for(int i = 1;i < cnt;i++)pre[i] = pre[i - 1] ^ x[i];
		for(int i = 0;i < cnt;i++){
			for(int j = 0;j < cnt;j++)ans = max(ans,(int)((pre[i] ^ pre[j] ^ a).count()));
		}
	}
	return ans;
}
void init(signed c,signed t){
}
void starmap(signed n,signed m,signed k,signed p,vector<signed> u,vector<signed> v){
	cnt = 0;
	for(int i = 1;i <= n;i++){
		for(int j = 1;j < i;j++)num[i][j] = cnt++;
	}
	for(int S = 0;S < (1 << n);S++){
		if(__builtin_popcount(S) == k){
			bitset<N * N> tmp;
			for(int i = 1;i <= n;i++){
				if(!(S & (1 << i - 1)))continue;
				for(int j = 1;j < i;j++){
					if(!(S & (1 << j - 1)))continue;
					tmp[num[i][j]] = true;
				}
			}
			insert(tmp);
		}
	}
	bitset<N * N> etmp;
	for(int i = 0;i < m;i++)etmp[num[v[i]][u[i]]] = true;
	report(calc(etmp));
}
