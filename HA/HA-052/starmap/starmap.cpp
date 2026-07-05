#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
typedef long long ll;

void init(int c, int t) {
    return;
}

int e[510][510],k[510];
int ans;
mt19937 mt(time(nullptr));
void starmap(int n, int m, int k, int p, std::vector<int> u, std::vector<int> v) {
    for(int i=1;i<=n;++i){
    	for(int j=1;j<=n;++j){
    		e[i][j]=0;
		}
	}
	ans=m;
	for(int i=0;i<m;++i){
    	e[u[i]][v[i]]=e[v[i]][u[i]]=1;
	}
	
	for(int i=1;i<=30000;++i){
		map<int,int> mp;
		
		vector<int> v;
		for(int j=1;j<=k;++j){
			int tmp=mt()%n+1;
			while(mp[tmp]){
				tmp=mt()%n+1;
			}
			mp[tmp]=1;
			v.push_back(tmp);
		}
		for(int j=0;j<k;++j){
			for(int k1=j+1;k1<k;k1++){
				e[v[j]][v[k1]]^=1;
				e[v[k1]][v[j]]^=1;
			}
		}
		int cnt=0;
		for(int i=1;i<=n;++i){
			for(int j=i+1;j<=n;++j){
				cnt+=e[i][j];
			}
		}
		ans=max(ans,cnt);
	}
	report(ans);
	
}
