#include "perm.h"
#include<bits/stdc++.h>
namespace Exber{
	const int N=3e4+10;
	void init(int c, int t){
		return;
	}
	int f[N],g[N],ans[N];
	bool vis[N];
	void cle(){
		memset(f,0,sizeof(f));
		memset(g,0,sizeof(g));
		memset(ans,0,sizeof(ans));
		memset(vis,0,sizeof(vis));
	}
	int get(int l,int r){return query(l-1,r-1);}
	std::vector<int> perm(int n){
		cle();
		g[1]=f[n]=n;
		int k=1;
		for(int i=n-1;i>=1;i--){
			f[i]=get(1,i);
			if(f[i]==0){
				k=i+1;
				break;
			}
		}
		for(int i=k;i>=2;i--)g[i]=get(i,n);
		ans[k]=0;vis[0]=true;
		std::vector<std::pair<int,int>> v1;
		for(int i=k+1;i<=n;i++){
			if(f[i]!=f[i-1]){
				ans[i]=f[i-1];
				vis[ans[i]]=true;
			}else v1.push_back({f[i],i});
		}
		for(int i=k-1;i>=1;i--){
			if(g[i]!=g[i+1]){
				ans[i]=g[i+1];
				vis[ans[i]]=true;
			}else v1.push_back({g[i],i});
		}
		std::sort(v1.begin(),v1.end());
		int res=0;
		for(auto i:v1){
			int pos=i.second;
			while(vis[res])res++;
			ans[pos]=res;vis[res]=true;
		}
		std::vector<int> ans1;
		for(int i=1;i<=n;i++)ans1.push_back(ans[i]);
		return ans1;
	}
	
}
void init(int c, int t) {
	Exber::init(c,t);
}
std::vector<int> perm(int n) {
	return Exber::perm(n);
}
