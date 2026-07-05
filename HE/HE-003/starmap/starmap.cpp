#include "starmap.h"
#include<bits/stdc++.h>
#define IL inline
#define mp make_pair
#define pb push_back
#define rpt(a,b,c) for(int a=b;a<=c;a++)
#define tpr(a,b,c) for(int a=b;a>=c;a--)
using namespace std;
typedef long long LL;
const int N=510;
int cid,e[N][N];
void init(int c,int t){cid=c;}
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v){
	rpt(i,1,n)rpt(j,i+1,n)e[i][j]=0;
	rpt(i,0,m-1)e[u[i]][v[i]]=1;
	vector<vector<int> > ans;
	
	rpt(i,1,n)rpt(j,i+1,n-1)if(!e[i][j]){
		vector<int> s;
		s.pb(i),s.pb(j),s.pb(n),ans.pb(s);
		e[i][j]^=1,e[i][n]^=1,e[j][n]^=1;
	}
	int pre=0;
	rpt(i,1,n-1)if(!e[i][n]){
		if(!pre)pre=i;
		else{
			vector<int> s;
			s.pb(pre),s.pb(i),s.pb(n),ans.pb(s);
			e[pre][n]^=1,e[i][n]^=1,e[pre][i]^=1,pre=0;
		}
	}
	int tot=0;
	rpt(i,1,n)rpt(j,i+1,n)tot+=e[i][j];
	report(tot);
	for(auto i:ans)invert(i);
}
