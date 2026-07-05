#include <bits/stdc++.h>
#include "starmap.h"
std::bitset<505> bs[505];
std::bitset<505> nowbs[505];
std::bitset<505> flip;
std::vector<int>ret;
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
	int ans=0;
	for(int i=1;i<=n;i++)bs[i].reset(),nowbs[i].reset();
	for(int i=0;i<m;i++){
		bs[u[i]][v[i]]=1;
		bs[v[i]][u[i]]=1;
		nowbs[u[i]][v[i]]=1;
		nowbs[v[i]][u[i]]=1;
		ans++;
	}
	if(k==2){
		report((n-1)*n/2);
		for(int j=1;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				if(!bs[j][k])invert(std::vector<int>{j,k});
			}
		}
	}
	else if(k==3){
		int maxn=0,maxcnt=-1;
		for(int i=1;i<=n;i++){
			flip.reset();
			for(int j=1;j<=n;j++){
				for(int k=j+1;k<=n;k++){
					if(j==i || k==i)continue;
					if(!bs[j][k])flip[j]=flip[j]^1,flip[k]=flip[k]^1;
				}
			}
			int cnt=(flip^bs[i]).count();
			if(cnt>maxcnt)maxn=i,maxcnt=cnt;
		}
		report((n-1)*(n-2)/2+maxcnt+(n-1-maxcnt)/2);
		int i=maxn;
		flip.reset();
		int cnt=0;
		for(int j=1;j<=n;j++){
			for(int k=j+1;k<=n;k++){
				if(j==i || k==i)continue;
				if(!bs[j][k])flip[j]=flip[j]^1,flip[k]=flip[k]^1,invert(std::vector<int>{i,j,k}),cnt++;
			}
		}
		std::bitset<505>now=flip^bs[i];
		int last=-1;
		for(int j=1;j<=n;j++){
			if(j==i)continue;
			if(!now[j]){
				if(last==-1)last=j;
				else{
					invert(std::vector<int>{i,j,last});
					cnt++;
					last=-1;
				}
			}
		}
	}
	
}
