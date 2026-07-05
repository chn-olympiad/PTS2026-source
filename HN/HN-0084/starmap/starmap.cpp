#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}

void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	vector<int> tot;
	for(int i = 0;i <= n;i++){
		tot.push_back(0);
	}
	for(int i = 0;i < m;i++){
		tot[u[i]]++,tot[v[i]]++;
	}
	int ans = n*(n-1)/2;
	if(k % 2 == 1){
		int num = 0;
		for(int i = 1;i <= n;i++){
			num += (tot[i] % 2 != (n-1) % 2);
		}
		ans -= (num+1)/2;
		if(num == 0&&k != 3&&m != ans){
			ans = max(ans-3,0);
		}
	}
	int eu = k*(k-1)/2;;
	if(eu%2 == 0&&m%2 != ans % 2){
		ans--;
	}
    report(max(ans,m));
}
