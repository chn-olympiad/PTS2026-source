#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=507;
int n,m,a[N][N],vis[N],num,sum;
vector<int> ans[N*N];
void init(int c,int t){
	return;
}
bool dfs(int x,int k){
	if(x>n){
		if(k) return 0;
		int res=0;
		for(int i=1;i<=n;i++){
			if(!vis[i]) continue;
			for(int j=i+1;j<=n;j++){
				if(!vis[j]) continue;
				if(a[i][j]) res--;
				else res++;
			}
		}
		if(res>0){
			vector<int> v;
			for(int i=1;i<=n;i++) if(vis[i]) v.push_back(i);
			ans[++num]=v;
			for(int i=1;i<=n;i++){
				if(!vis[i]) continue;
				for(int j=i+1;j<=n;j++){
					if(!vis[j]) continue;
					a[i][j]=!a[i][j],a[j][i]=!a[j][i];
				}
			}
			sum+=res;
			return 1;
		}
		else return 0;
	}
	bool op=dfs(x+1,k);
	if(op){
		return 1;
	}
	if(k){
		vis[x]=1;
		bool op=dfs(x+1,k-1);
		vis[x]=0;
		if(op) return 1;
	}
	return 0;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    if(k==3){
    	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) a[i][j]=1;
    	for(int i=0;i<m;i++) a[u[i]][v[i]]=0,a[v[i]][u[i]]=0;
    	int cnt=0;
    	while(1){
    		bool op=0;
    		for(int i=1;i<=n;i++){
    			int la=0;
    			for(int j=1;j<=n;j++){
    				if(j==i||!a[i][j]) continue;
    				if(!la) la=j;
    				else{
    					a[i][j]=0,a[j][i]=0;
    					a[i][la]=0,a[la][i]=0;
    					a[j][la]^=1,a[la][j]^=1;
    					op=1,ans[++cnt]=(vector<int>){i,j,la};
    					la=0;
					}
				}
			}
			if(!op) break;
		}
		int res=0;
		for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) res+=a[i][j];
		report(n*(n-1)/2-res);
		for(int i=1;i<=cnt;i++) invert(ans[i]),ans[i].clear();
	}
	else if(n<=18){
		for(int i=0;i<m;i++) a[u[i]][v[i]]=1,a[v[i]][u[i]]=1;
		sum=m,num=0;
		while(dfs(1,k)){
			cout<<1;
			continue;
		}
		report(sum);
		for(int i=1;i<=num;i++) invert(ans[i]),ans[i].clear();
	}
	else cout<<"It's too hard.";
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) a[i][j]=0;
}
