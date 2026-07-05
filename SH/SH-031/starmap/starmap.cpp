#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
#define pb push_back
#define N 510
void init(int c,int t){
	return ;
}
int c[N][N],deg[N];
set<int> s[N];
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	memset(c,0,sizeof(c));
	for(int i=1;i<=n;i++){
		s[i].clear();
	}
	if(k%2==1){
		for(int i=1;i<=n;i++){
			deg[i]=n-1;
		}
		for(int i=1;i<=m;i++){
			deg[u[i-1]]--;
			deg[v[i-1]]--;
		}
		int cnt=0;
		for(int i=1;i<=n;i++){
			cnt+=(deg[i]%2==1);
		}
		if(k*(k-1)/2%2==0){
			int now=m;
			while(now+2<=n*(n-1)/2){
				now+=2;
			}
			report(min(now,n*(n-1)/2-cnt/2));
		}
		else{
			report(n*(n-1)/2-cnt/2);
		}
	}
	else{
		if(k*(k-1)/2%2==0){
			int now=m;
			while(now+2<=n*(n-1)/2){
				now+=2;
			}
			report(now);
		}
		else{
			report(n*(n-1)/2);
		}
	}
	if(k==3){
		int cnt=0;
		for(int i=1;i<=m;i++){
			c[u[i-1]][v[i-1]]=1;
		}
		for(int i=1;i<=n;i++){
			for(int j=1;j<=n;j++){
				if(i!=j){
					if(c[i][j]||c[j][i]){
						continue;
					}
					s[i].insert(j);
				}
			}
		}
		for(int i=1;i<=n;i++){
			while(s[i].size()>=2){
				int nl=(*s[i].rbegin());
				s[i].erase(nl);
				s[nl].erase(i);
				int nr=(*s[i].rbegin());
				s[i].erase(nr);
				s[nr].erase(i);
				vector<int> v;
				v.clear();
				v.pb(i);
				v.pb(nl);
				v.pb(nr);
				invert(v);
				if(s[nl].find(nr)!=s[nl].end()){
					s[nl].erase(nr);
					s[nr].erase(nl);
				}
				else{
					s[nl].insert(nr);
					s[nr].insert(nl);
				}
			}
		}
	}
	return ;
}