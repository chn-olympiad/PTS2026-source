#include<bits/stdc++.h>
#include "starmap.h"
using namespace std;
const int N=505;
int T,C;
set<int>s[N];
void init(int c,int t){C=c,T=t;}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v){
	for(int i=1;i<=n;i++){
		s[i].clear();
		for(int j=1;j<=n;j++){
			if(i!=j)s[i].insert(j);
		}
	}
	for(int i=0;i<m;i++){
		s[u[i]].erase(v[i]);
		s[v[i]].erase(u[i]);
	}
	int ans=n*(n-1);
	for(int i=1;i<=n;i++)ans-=s[i].size()%2;
	report(ans/2);
	for(int i=1;i<=n;i++){
		while(s[i].size()>1&&p>0){
			int x=*s[i].begin(),y=*next(s[i].begin());
			s[i].erase(x),s[i].erase(y);
			s[x].erase(i),s[y].erase(i);
			if((*s[x].lower_bound(y))==y)s[x].erase(y),s[y].erase(x);
			else s[x].insert(y),s[y].insert(x);
			vector<int>as(3);p--;
			as[0]=i,as[1]=x,as[2]=y;
			invert(as);
		}
	}
}