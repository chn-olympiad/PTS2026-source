#include "starmap.h"
#include<bits/stdc++.h>
#define N 505
using namespace std;

void init(int c,int t) {
    return;
}

int a[N][N],deg[N];
void inverse(int x,int y){
	if(a[x][y]) deg[x]--,deg[y]--;
	else deg[x]++,deg[y]++;
	a[x][y]^=1,a[y][x]^=1;
}

void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v) {
    memset(a,0,sizeof(a));
    memset(deg,0,sizeof(deg));
    for(int i=0;i<m;i++){
    	a[u[i]][v[i]]=a[v[i]][u[i]]=1;
    	deg[u[i]]++,deg[v[i]]++;
	}
	if(k==2){
		report(n*(n-1)/2);
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(!a[i][j]) invert({i,j}); 
			}
		}
		return;
	}
	if(k==3){
		vector<vector<int> > ans;
    	while(1){
    		int p=0;
    		for(int i=1;i<=n;i++) if(deg[i]<=n-3) p=i;
    		if(!p) break;
    		int x=0,y=0;
    		for(int i=1;i<=n;i++){
    			if(i!=p&&!a[p][i]){
    				if(!x) x=i;
    				else y=i;
				}
			}
			ans.push_back({p,x,y});
			inverse(p,x);
			inverse(p,y);
			inverse(x,y);
		}
		int ans2=0;
		for(int i=1;i<=n;i++) ans2+=deg[i];
		report(ans2/2); 
		for(int i=0;i<ans.size();i++) invert(ans[i]);
		return;
	}
	if(k%2==0){
		if(k*(k-1)/2%2==0&&m%2!=n*(n-1)/2%2) report(n*(n-1)/2-1);
		else report(n*(n-1)/2);
		return;
	}
	int cnt=0;
	for(int i=1;i<=n;i++) if(deg[i]%2!=(n-1)%2) cnt++;
	if(cnt==0){
		if(k*(k-1)/2%2==0&&m%2!=n*(n-1)/2%2) report(n*(n-1)/2-3);
		else report(n*(n-1)/2);
	}else{
		if(k*(k-1)/2%2==0&&m%2!=(n*(n-1)/2-cnt/2)%2) report(n*(n-1)/2-cnt/2-1);
		else report(n*(n-1)/2-cnt/2);
	}
}




/*


g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
starmap.exe < starmap8.in > starmap.out


*/




