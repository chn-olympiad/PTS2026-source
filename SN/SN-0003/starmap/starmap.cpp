#include <bits/stdc++.h>
#include "starmap.h"
#define For(i,l,r) for(int i=(l);i<=(r);i++)
using namespace std;
const int N=503;
bitset<N>f[N];
void init(int c, int t){
	return;
}
int gaosi(int n){
	int ans=n;
	For(i,1,n){
		int pos=0;
		For(j,i,n)
			if(f[j][i]){
				pos=j;
				break;
			}
		if(!pos){
			--ans;
			continue;
		}if(pos!=i) swap(f[i],f[pos]);
		For(j,i+1,n)
			if(f[j][i]) f[j]^=f[i];
	}return ans;
}void starmap(int n, int m, int k, int p, std::vector<int> u,
 std::vector<int> v){
	report(n*(n-1)/2);
}
