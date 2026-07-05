#include<bits/stdc++.h>
#include "perm.h"

void init(int c, int t) {
	const int N = 3 * 1e4 + 10;
	int n,p[N];
	t--;
	while(t--){
		std::cin>>n;
		for(int i=0;i<n;i++){
			std::cin>>p[i];
		}
	}
	
    return;
}
std::vector<int> perm(int n) {
	freopen("perm.in","r",stdin);
	freopen("perm.out","w",stdout);
	std::vector<int> qq(n,-1);
	bool num[n];
	for(int i=0;i<n;i++)num[i] = 0;
	int ll = n-2,rr = 1;
	while(ll >= 0 && rr <= n-1){
		int f = query(0,ll),e = query(rr,n-1);
		if(num[f] == 0){
			num[f] = 1;
			qq[ll+1] = f;
		}
		if(num[e] == 0){
			num[e] = 1;
			qq[rr-1] = e;
		}
		ll--;
		rr++;
	}
	for(int i=0;i<n;i++){
		if(qq[i] == -1){
			for(int j=0;j<n;j++){
				if(num[j] == 0){
					qq[i] = j;
					num[j] = 1;
					break;
				}
			}
			continue;
		}
	}
	
    return qq;
}
