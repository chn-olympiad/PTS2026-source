#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
void init(int c,int t){
	return;
}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	map<int,int> cnt;
	int ans=0,sum=0;
	for(int i=0;i<m;i++) cnt[u[i]]++,cnt[v[i]]++;
	if(k&1){
		for(int i=1;i<=n;i++){
			if(((n-1)&1)!=(cnt[i]&1)) ans+=n-2,sum++;
			else ans+=n-1;
		}
		ans/=2;
		if(!((k*(k-1)/2)&1) && (ans&1)!=(m&1)){
			if(sum) ans--;
			else ans-=3;
		}
	}else{
		ans=n*(n-1)/2;
		if(!((k*(k-1)/2)&1)) if((m&1)!=(ans&1)) ans--;
	}
	report(ans);
}
