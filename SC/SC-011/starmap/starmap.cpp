#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
vector < vector < int > > ans;bitset < 510 > a[510];
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	if(k==3){
		ans.clear();
		for(int i=1;i<=n;++i) for(int j=1;j<=n;++j) a[i][j]=(i!=j);
		for(int i=0;i<m;++i) a[u[i]][v[i]]=a[v[i]][u[i]]=0;
		int fg=1;
		while(fg){
			fg=0;
			for(int i=1;i<=n;++i){
				if(a[i].count()>=2){
					int las=0;
					for(int j=1;j<=n;++j){
						if(!a[i][j]) continue;
						if(las){
							a[las].flip(j);
							a[las].flip(i);
							a[i].flip(j);
							a[i].flip(las);
							a[j].flip(i);
							a[j].flip(las);
							ans.emplace_back((vector<int>){i,j,las});
							fg=1;las=0;
						}else las=j;
					}
				}
			}
		}
		int res=0;
		for(int i=1;i<=n;++i){
			res+=a[i].count();
			a[i].reset();
		}
		res/=2;
		report(n*(n-1)/2-res);
		for(auto x:ans) invert(x);
	}else {
		report(n*(n-1)/2);
	}
}