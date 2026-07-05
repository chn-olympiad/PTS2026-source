#include <cstdio>
#include <algorithm>
#include <cstring>
#include <vector>
#include <set>
#include <bitset>
#include <cassert>
#include "starmap.h"
using namespace std; 

void report(int c);
void invert(vector<int> s);
int c;
void init(int _,int t){
	c=_;
}
int deg[510],n,m,k,p,cur,tot,corris[510][510];
bool es[510][510];
bitset<160> lb[160],comp[160],ins,pts;
vector<int> hlps[160];
bool insert(int id){
	pts.reset();
	if(id!=-1){
		pts[id]=1;
	}
	for(int i=0;i<cur;i++){
		if(ins[i]){
			if(lb[i][i]){
				ins^=lb[i];
				pts^=comp[i];
			}else{
				lb[i]=ins;
				comp[i]=pts;
				return 1;
			}
		}
	}
	return 0;
}
vector<int> ark;
void dfs(int p,int c){
	if(c==k){
		ins.reset();
		for(int i=0;i<k;i++){
			for(int j=i+1;j<k;j++){
				ins[corris[ark[i]][ark[j]]]=1;
			}
		}
		if(insert(tot+1)){
			hlps[++tot]=ark;
		}
	}else{
		for(int i=p+1;i<=n;i++){
			ark.push_back(i);
			dfs(i,c+1);
			ark.pop_back();
		}
	}
}
void starmap(int _n,int _m,int _k,int _p,vector<int> us,vector<int> vs){
	n=_n;
	m=_m;
	k=_k;
	p=_p;
	memset(deg,0,sizeof(deg));
	memset(es,0,sizeof(es));
	for(int i:us){
		deg[i]++;
	}
	for(int i:vs){
		deg[i]++;
	}
	if(k%4==2){
		report(n*(n-1)/2);
	}else if(k%4==3){
		int cnt=0;
		for(int i=1;i<=n;i++){
			cnt+=(n-1-deg[i])&1;
		}
		report(n*(n-1)/2-cnt/2);
	}else if(k%4==0){
		report(n*(n-1)/2-((n*(n-1)/2)%2!=m%2));
	}else{
		int cnt=0;
		for(int i=1;i<=n;i++){
			cnt+=(n-1-deg[i])&1;
		}
		int cur=n*(n-1)/2-cnt/2;
		if(cur%2==m%2){
			report(cur);
		}else{
			report(cur-(cnt?1:3));
		}
	}
	if(k==3){
		for(int i=0;i<m;i++){
			es[us[i]][vs[i]]=1;
		}
		for(int i=2;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				if(!es[i][j]){
					invert(vector<int>({1,i,j}));
					es[i][j]^=1;
					es[1][i]^=1;
					es[1][j]^=1;
				}
			}
		}
		int lst=0;
		for(int i=2;i<=n;i++){
			if(!es[1][i]){
				if(lst){
					invert(vector<int>({1,lst,i}));
					es[1][i]^=1;
					es[lst][i]^=1;
					es[1][lst]^=1;
					lst=0;
				}else{
					lst=i;
				}
			}
		}
		return;
	}
	if(n<=18){
		cur=0;
		for(int i=1;i<=n;i++){
			for(int j=i+1;j<=n;j++){
				corris[i][j]=corris[j][i]=cur++;
			}
		}
		tot=0;
		dfs(0,0);
		ins.reset();
		if(k%4==2){
			for(int i=1;i<=n;i++){
				for(int j=i+1;j<=n;j++){
					ins[corris[i][j]]=1;
				}
			}
		}else if(k%4==3){
			for(int i=1;i<=n;i++){
				for(int j=i+1;j<=n;j++){
					ins[corris[i][j]]=1;
				}
			}
			int lst=0;
			for(int i=1;i<=n;i++){
				if(deg[i]%2!=(n-1)%2){
					if(lst){
						ins[corris[lst][i]]=0;
						lst=0;
					}else{
						lst=i;
					}
				}
			}
		}else if(k%4==0){
			for(int i=1;i<=n;i++){
				for(int j=i+1;j<=n;j++){
					ins[corris[i][j]]=1;
				}
			}
			if(m%2!=(n*(n-1)/2)%2){
				ins[corris[1][2]]=0;
			}
		}else{
			for(int i=1;i<=n;i++){
				for(int j=i+1;j<=n;j++){
					ins[corris[i][j]]=1;
				}
			}
			int lst=0,tmp=n*(n-1)/2;
			for(int i=1;i<=n;i++){
				if(deg[i]%2!=(n-1)%2){
					if(lst){
						ins[corris[lst][i]]=0;
						lst=0;
						tmp--;
					}else{
						lst=i;
					}
				}
			}
			if(tmp%2!=m%2){
				for(int i=1;i<=n;i++){
					for(int j=i+1;j<=n;j++){
						if(!ins[corris[i][j]]){
							int p=(min(i,j)!=1?1:(max(i,j)!=2?2:3));
							ins[corris[i][p]]=0;
							ins[corris[j][p]]=0;
							ins[corris[i][j]]=1;
							goto die;
						}
					}
				}
				ins[corris[1][2]]=ins[corris[2][3]]=ins[corris[1][3]]=0;
				die:;
			}
		}
		for(int i=0;i<m;i++){
			ins[corris[us[i]][vs[i]]]=!ins[corris[us[i]][vs[i]]];
		}
		bool __=insert(-1);
		//assert(!__);
		for(int i=1;i<=tot;i++){
			if(pts[i]){
				invert(hlps[i]);
			}
		}
		for(int i=0;i<=cur;i++){
			lb[i].reset();
		}
		return;
	}
}
