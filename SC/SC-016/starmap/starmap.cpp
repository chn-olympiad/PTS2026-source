#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
int bh;
void init(int c,int t){
	bh=c;
	return;
}
bool ct[501][501];
int gs[501];
vector<int>zc[250001];
int zc2[1000];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	for(int v=1;v<=n;++v){
		for(int var=1;var<=n;++var){
			ct[v][var]=0;
		}
		gs[v]=0;
	}
	for(int i=0;i<m;++i){
		ct[u[i]][v[i]]=1;
		ct[v[i]][u[i]]=1;
		++gs[u[i]];
		++gs[v[i]];
	}
	if(k==3){
		for(int v=1;v<=n;++v){
			ct[v][v]=1;
		}
		int a,b(0);
		while(true){
			a=0;
			for(int v=1;v<=n;++v){
				if(gs[v]<n-2){
					a=v;
					break;
				}
			}
			if(!a)break;
			zc[b].clear();
			zc[b].push_back(a);
			for(int v=1;v<=n&&zc[b].size()<3;++v){
				if(!ct[a][v]){
					ct[a][v]=1;
					ct[v][a]=1;
					++gs[a];
					++gs[v];
					zc[b].push_back(v);
				}
			}
			if(ct[zc[b][1]][zc[b][2]]){
				ct[zc[b][1]][zc[b][2]]=0;
				ct[zc[b][2]][zc[b][1]]=0;
				--gs[zc[b][1]];
				--gs[zc[b][2]];
			}
			else{
				ct[zc[b][1]][zc[b][2]]=1;
				ct[zc[b][2]][zc[b][1]]=1;
				++gs[zc[b][1]];
				++gs[zc[b][2]];
			}
			++b;
		}
		a=0;
		for(int v=1;v<=n;++v){
			a=a+gs[v];
		}
		report(a>>1);
		for(int v=0;v<b;++v){
			invert(zc[v]);
		}
		return;
	}
	if(bh<=2||1){
		int a,b,c(0);
		while(true){
			b=0;
			for(int v=3;v<(1<<n);++v){
				a=0;
				for(int var=0;var<n;++var){
					if(v&(1<<var)){
						++a;
					}
				}
				if(a!=k){
					continue;
				}
				a=0;
				for(int var=0;var<n;++var){
					if(v&(1<<var)){
						for(int va=var+1;va<n;++va){
							if((v&(1<<va))&&ct[var+1][va+1]){
								++a;
							}
						}
					}
				}
				if(a*2<(k*(k-1)/2)){
					b=v;
					break;
				}
			}
			if(!b)break;
			zc2[c]=b;
			++c;
			for(int v=0;v<n;++v){
				if(b&(1<<v)){
					for(int var=v+1;var<n;++var){
						if(b&(1<<var)){
							if(ct[v+1][var+1]){
								ct[v+1][var+1]=0;
								ct[var+1][v+1]=0;
								--gs[v+1];
								--gs[var+1];
							}
							else{
								ct[v+1][var+1]=1;
								ct[var+1][v+1]=1;
								++gs[v+1];
								++gs[var+1];
							}
						}
					}
				}
			}
		}
		a=0;
		for(int v=1;v<=n;++v){
			a=a+gs[v];
		}
		report(a>>1);
		vector<int>cc;
		for(int v=0;v<c;++v){
			cc.clear();
			for(int var=0;var<n;++var){
				if(zc2[v]&(1<<var)){
					cc.push_back(var+1);
				}
			}
			invert(cc);
		}
		return;
	}
	return;
}