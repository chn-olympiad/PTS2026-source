#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int tot,ans,nn,maxx;
vector<vector<int> > res;
vector<vector<int> > g,gg;
vector<int> v,las;
void conn(vector<vector<int> > &v,int u,int vv,int val){
	v[min(u,vv)][max(u,vv)]=val;
}
int get(vector<vector<int> > v,int u,int vv){
	return v[min(u,vv)][max(u,vv)];
}
void dfs(int x,int len,int now){
	if(x>len){
		if(maxx<now){
			maxx=now;
			las=v;
//			for(int i=1;i<=nn;++i){
//				for(int j=1;j<=nn;++j) cout<<get(g,i,j)<<' ';
//				cout<<'\n';
//			}
			gg=g;
		}
		return;
	}
	for(int i=1;i<=nn;++i){
		int tmp=now,f=0;
		for(int j=0;j<v.size();++j){
			if(v[j]==i){
				f=1;
				break;
			}
			now+=(get(g,i,v[j])?-1:1);
		}
		if(f){
			now=tmp;
			continue;
		}for(int j=0;j<v.size();++j){
			conn(g,i,v[j],!get(g,i,v[j]));
		}
		v.push_back(i);
		dfs(x+1,len,now);
		now=tmp;
		v.pop_back();
		for(int j=0;j<v.size();++j){
			conn(g,i,v[j],!get(g,i,v[j]));
		}
	}
}
void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	nn=n;
	res.clear();
	v.clear();
	g.resize(n+5);
	for(int i=1;i<=n;++i) g[i].resize(n+5);
	for(int i=1;i<=n;++i) for(int j=1;j<=n;++j) g[i][j]=0;
	tot=0;
	for(int i=0;i<u.size();++i) conn(g,u[i],v[i],1),++tot;
//	for(int i=1;i<=nn;++i){
//		for(int j=1;j<=nn;++j) cout<<get(g,i,j)<<' ';
//		cout<<'\n';
//	}
	gg=g;
	ans=tot;
	for(int i=1;i<=p;++i){
		maxx=0;
		dfs(1,k,0);
		if(maxx==0) break;
		res.push_back(las);
		ans+=maxx;
		g=gg;
//		for(int it:las) cout<<it<<' ';
//		cout<<'\n';
	}
//	cout<<ans<<'\n';
	report(ans);
	for(int i=0;i<res.size();++i){
//		for(int it:res[i]) cout<<it<<' ';
//		cout<<'\n';
		invert(res[i]);
	}
//    report(6);
//    invert(std::vector<int>{1, 3});
//    invert(std::vector<int>{1, 4});
//    invert(std::vector<int>{2, 4});
//    invert(std::vector<int>{3, 4});
//g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
}
