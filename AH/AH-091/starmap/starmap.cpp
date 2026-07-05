#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;
const int N=5e2+10,M=1e4+10;       
int a[N][N],tans;
pair<int,int>b[N];
vector<vector<int>>ans;
vector<int>now;
bool cmp(pair<int,int> a,pair<int,int> b){
	return a.second<b.second;
}
void init(int c, int t) {
	srand(time(NULL));
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,std::vector<int> v) {
	memset(a,0,sizeof(a));
	for(int i=1;i<=n;i++) b[i].first=i;
	for(int i=0;i<m;i++)
		a[u[i]][v[i]]=a[v[i]][u[i]]=1;
	tans=m;
	for(int i=1,j=0;i<=M;i++){
		if(j>=p) break;
		int tot=0;
		for(int j=1;j<=n;j++) b[j].second=rand();
		sort(b+1,b+n+1,cmp);
		for(int j=1;j<=k;j++)
			for(int l=1;l<=k;l++)
				if(j!=l)tot+=a[b[j].first][b[l].first];
		tot/=2;
		if(2*tot>k*(k-1)/2) continue;
		for(int j=1;j<=k;j++) now.push_back(b[j].first);
		ans.push_back(now);
		tans-=tot;
		tans+=k*(k-1)/2-tot;
		for(int j=1;j<=k;j++)
			for(int l=1;l<=k;l++)
				a[b[j].first][b[l].first]^=1;
		j++;now.clear();
	}
	report(tans);
	for(int i=0;i<ans.size();i++){
		invert(ans[i]);
	}
}
//g++ grader.cpp starmap.cpp -o starmap -std=gnu++14 -O2 -static
