#include "starmap.h"
#include<bits/stdc++.h>
namespace mys{
	int flag1=0,flag2=0;
	int deg[505];
	bool g1[505][505],g2[505][505];	
	void gz2(int n){
		for(int i=1;i<=n-1;i++){
			int u=-1;
			for(int j=i+1;j<=n;j++){
				if(g1[i][j]!=g2[i][j]){
					if(u==-1) u=j;
					else{
						std::vector<int>h; h.clear();
						h.push_back(i); h.push_back(u); h.push_back(j);
						// std::cerr<<i<<' '<<u<<' '<<j<<'\n';
						invert(h);
						g1[i][u]=!g1[i][u];
						g1[u][i]=!g1[u][i];
						g1[i][j]=!g1[i][j];
						g1[j][i]=!g1[j][i];
						g1[j][u]=!g1[j][u];
						g1[u][j]=!g1[u][j];
						u=-1;
					}
				}
			}
		}
	}
	int popcnt(int u){
		int res=0; while(u){
			u&=u-1; res++;
		}	return res;
	}
	int tow(int u,int n){
		int res=0;
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(u&(1<<i-1)&&u&(1<<j-1)){
					res=res<<1|1;
				}else res=res<<1;
			}
		}
		return res;
	}
	int zh[30],zh2[30],cnt;//zh -> edge  zh2 -> report
	int d[30];//xian xing ji of zh
	int ncur=0,nch=0;
	void check(int cur,int ch){
		if(popcnt(cur)>popcnt(ncur)){
			ncur=cur; nch=ch;
		}
	}
	bool ins(int u){
		for(int i=30;i>=0;i--){
			if(!(u&(1<<i))) continue;
			if(!d[i]){
				d[i]=u; return 1;
			}u^=d[i];
		}
		return 0;
	}
	void dfs(int k,int cur,int ch){
		if(k>cnt){
			check(cur,ch); return;
		}
		dfs(k+1,cur,ch); dfs(k+1,cur^zh[k],ch^(1<<k));
	}
	void solve1(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v){
		memset(d,0,sizeof(d)); memset(zh,0,sizeof(zh)); memset(zh2,0,sizeof(zh2));
		ncur=nch=cnt=0;
		for(int i=1;i<(1<<n);i++){
			if(popcnt(i)==k){
				int h=tow(i,n);
				if(ins(h)){
					cnt++; zh[cnt]=h; zh2[cnt]=i;
					// std::cerr<<"zh["<<cnt<<"]="<<h<<"\tzh2["<<cnt<<"]="<<i<<'\n';
				}
			}
		}
		int g[10][10]; memset(g,0,sizeof(g));
		for(int i=0;i<m;i++){
			g[u[i]][v[i]]=g[v[i]][u[i]]=1;
		}
		int cur=0;
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(g[i][j]){
					cur=cur<<1|1;
				}else cur=cur<<1;
			}
		}
		dfs(1,cur,0);
		report(popcnt(ncur));
		// std::cerr<<"ncur="<<ncur<<" nch="<<nch<<"\n";
		for(int i=1;i<=cnt;i++){
			if(nch&(1<<i)){
				std::vector<int>ddd; ddd.clear();
				for(int j=1;j<=n;j++){
					if(zh2[i]&(1<<j-1)){
						ddd.push_back(j);
					}
				}
				// for(auto klkk:ddd) std::cerr<<klkk<<' '; std::cerr<<'\n';
				invert(ddd);
			}
		}
	}
	void solve2(int n,int m,int k,int p,std::vector<int>u,std::vector<int>v){
		memset(g1,0,sizeof(g1)); memset(g2,0,sizeof(g2)); memset(deg,0,sizeof(deg));
		for(int i=0;i<m;i++){
			deg[u[i]]++; deg[v[i]]++; g1[u[i]][v[i]]=g1[v[i]][u[i]]=1;
		}
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				g2[i][j]=i!=j;
			}
		}
		int na=n*(n-1)/2;
		int pos=-1;
		for(int i=1;i<=n;i++){
			if((deg[i]^(n-1))&1){
				if(pos==-1) pos=i;
				else{
					g2[pos][i]=g2[i][pos]=0; na--; pos=-1;
				}
			}
		}
		report(na); gz2(n);
	}
}

void init(int c, int t) {
	if(c>=5&&c<=7) mys::flag2=1;
	else if(c<=2) mys::flag1=1;
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int>u,std::vector<int>v) {
    if(mys::flag1) mys::solve1(n,m,k,p,u,v);
    else if(mys::flag2) mys::solve2(n,m,k,p,u,v);
}