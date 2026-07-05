#include "starmap.h"
#include <bits/stdc++.h>;
using namespace std;
void init(int c, int t) {
    return;
}
int id(int x,int y){
	return (x-2)*(x-1)/2+y-1;
}
struct bs{
	int b[30];
	bitset<100> vis[30];
	void clr(){for(int i=0;i<30;i++) b[i]=0,vis[i].reset();}
	bool ins(int id,int x,bool tp){
		bitset<100> r=0;r[id]=1;
		for(int i=29;~i;i--)
			if(x>>i&1){
				if(!b[i]){
					if(tp) b[i]=x,vis[i]=r;
					return 1;
				}
				x^=b[i],r^=vis[i];
			}
		return 0;
	}
	bitset<100> gt(int x){
		bitset<100> r=0;
		for(int i=29;~i;i--)
			if(x>>i&1)
				x^=b[i],r^=vis[i];
		return r;
	}
}bas;
int dfs(int x,int n,int sta,int pc,int vl){
	if(pc<0||n-x<pc) return 0;
	if(x==n){
		if(!bas.ins(0,sta^vl,0)) return vl;
		return 0;
	}
	int res=dfs(x+1,n,sta,pc,vl);
	if(res) return res;
	return dfs(x+1,n,sta,pc-1,vl|(1<<x));
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
    std::vector<int> v) {
    if(k==3){
	    bitset<505> vis[n+5];
	    for(int i=1;i<=n;i++)
	    	for(int j=1;j<=n;j++)
	    		vis[i][j]=(i!=j);
	    for(int i=0;i<m;i++) vis[u[i]][v[i]]=vis[v[i]][u[i]]=0;
	    vector<vector<int>> vc;
	    while(1){
	    	bool flg=0;
	    	for(int i=1;i<=n;i++)
	    		while(vis[i].count()>1){
	    			int x=vis[i]._Find_first();
	    			vis[i][x]=vis[x][i]=0;
	    			int y=vis[i]._Find_first();
	    			vis[i][y]=vis[y][i]=0;
	    			vis[x][y]=vis[y][x]=!vis[x][y];
	    			vc.push_back({i,x,y});
	    			flg=1;
				}
			if(!flg) break;
		} 
		int res=0;
		for(int i=1;i<=n;i++) 
			res+=n-vis[i].count()-1;	
		report(res/2);
	//	cerr<<vc.size()<<'\n';
		for(auto x:vc) 
			invert(x);
		return ;
	}
	int sta=0;
	for(int i=0;i<m;i++) sta|=1<<id(v[i],u[i]);
	bas.clr();
	vector<int> op,vc;
	for(int i=0;i<(1<<n);i++)
		if(__builtin_popcount(i)==k){
			op.push_back(i);
			int vl=0;
			for(int j=1;j<=n;j++) 
				for(int k=1;k<j;k++)
					if((i>>j-1&1)&&(i>>k-1&1))
						vl|=1<<id(j,k);
//			cerr<<vl<<'\n';
			bas.ins(op.size()-1,vl,1); 
		}
	for(int pc=n*(n-1)/2;pc>m;pc--){
		int res=dfs(0,n*(n-1)/2,sta,pc,0);
		if(res){
			report(pc);
			bitset<100> rs=bas.gt(sta^res);
			for(int i=0;i<op.size();i++)
				if(rs[i]){
					vector<int> vc;
					for(int j=1;j<=n;j++)
						if(op[i]>>j-1&1)
							vc.push_back(j);
					invert(vc);
				}
			return ;
		}
	}
	report(m);
//	int res=0;
//	for(int i=1;i<=n;i++) 
//		res+=n-vis[i].count()-1;	
//	report(res/2);
}
