#include<bits/stdc++.h>
#include"starmap.h"
using namespace std;
#define dbg(x) cerr<<#x":"<<(x)<<' '
#define dbe(x) cerr<<#x":"<<(x)<<endl
#define eb emplace_back
#define ep emplace
#define endl '\n'
using ll=long long;
using vi=vector<int>;
using vl=vector<ll>;
using tp=tuple<int,int>;

int C,T;
void init(int c,int t){
	C=c,T=t;
}

void work1(int n,int m,int p,const vi&U,const vi&V){
	vector<vi>grp(n+1,vi(n+1));
	vi du(n+1);
	for(int i=0;i<m;i++){
		grp[U[i]][V[i]]=grp[V[i]][U[i]]=1;
		du[U[i]]++,du[V[i]]++;
	}
	queue<int>q;
	for(int i=1;i<=n;i++){
		if(du[i]<=n-3)q.ep(i);
	}
	int ans=m;
	vector<vi>ivt;
	while(!q.empty()){
		int u=q.front();q.pop();
		vi lst;
		for(int v=1;v<=n;v++){
			if(v!=u&&!grp[u][v])lst.eb(v);
		}
		//dbe(u);
		while(lst.size()>=2){
			int v1=lst.back();lst.pop_back();
			int v2=lst.back();lst.pop_back();
			//dbg(v1),dbg(v2),dbg(grp[v1][v2]);
			grp[u][v1]=grp[v1][u]=1;
			grp[u][v2]=grp[v2][u]=1;
			bool o=1-grp[v1][v2];
			grp[v1][v2]=grp[v2][v1]=o;
			ans+=2+(o?1:-1);
			//dbe(ans);
			du[u]+=2,du[v1]+=(o?1:-1),du[v2]+=(o?1:-1);
			ivt.eb(vi{u,v1,v2});
			if(du[v1]<=n-3)q.ep(v1);
			if(du[v2]<=n-3)q.ep(v2);
		}
	}
	//dbe(ans);
	report(ans);
	for(auto v:ivt){
		invert(v);
	}
}

void starmap(int n,int m,int k,int p,vi U,vi V){
	vector<vi>bian(n+1);
	for(int i=0;i<m;i++){
		bian[U[i]].eb(V[i]);
		bian[V[i]].eb(U[i]);
	}
	if(5<=C&&C<=7){
		work1(n,m,p,U,V);
		return;
	}
}