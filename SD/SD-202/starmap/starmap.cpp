#include "starmap.h"
#include<bits/stdc++.h>
#define ppc __builtin_popcount
using namespace std;
const int N=510;
bool e[N][N]; int ct,id[N],st[(1<<18)+10],cs,w[(1<<18)+10],rc[N*N],pi[(1<<18)+10];
vector <vector<int> > o;
void init(int c, int t) {return;}
void cg(vector <int> d)
{
	int ts=d.size(); o.push_back(d);
	for(int i=0;i<ts;i++) for(int j=i+1;j<ts;j++)
	{
		int u=d[i],v=d[j];
		e[u][v]^=1,e[v][u]^=1;
	}
}
int tid[N],ci;
bool cmpw(int i,int j) {return w[i]>w[j];}
int chk(int n,int S)
{
	ci=0; int ts=0;
	for(int i=1;i<=n;i++) if((S>>(i-1))&1) tid[++ci]=i;
	for(int i=1;i<=ci;i++) for(int j=i+1;j<=ci;j++) ts+=(e[tid[i]][tid[j]]?-1:1);
	return ts;
}
int getrc(int n)
{
	int tr=0;
	for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) tr+=e[i][j];
	return tr;
}
int cei,ei[15][15],Sst[N*N];
queue <int> q;
unordered_map <int,int> pre;
void starmap(int n,int m,int k,int p,vector<int> u,vector<int> v)
{
	o.clear();
	for(int i=1;i<=n;i++) for(int j=1;j<=n;j++) e[i][j]=0;
	for(int i=0;i<m;i++) e[u[i]][v[i]]=e[v[i]][u[i]]=1;
	if(k==3)
	{
		for(int i=1;i<=n;i++)
		{
			ct=0;
			for(int j=1;j<i;j++) if(!e[i][j]) id[++ct]=j;
			for(int j=1;j<=ct;j++) for(int k=j+1;k<=ct;k++)
			{
				int x=id[j],y=id[k];
				if(!e[i][x]&&!e[i][y]&&!e[x][y]) cg(vector<int>{i,x,y});
			}
			for(int j=1;j<i;j++) if(!e[i][j]) for(int k=1;k<i;k++)
				if(j!=k&&!e[j][k]) {cg(vector<int>{i,j,k}); break;}
			ct=0;
			for(int j=1;j<i;j++) if(!e[i][j]) id[++ct]=j;
			for(int j=1;j*2<=ct;j++) cg(vector<int>{i,id[j*2],id[j*2-1]});
		}
		report(getrc(n));
		for(vector <int> tv:o) invert(tv);
	}
	else if(n<=8)
	{
		cei=cs=0,pre.clear(); int sS=0;
		for(int i=1;i<=n;i++) for(int j=i+1;j<=n;j++) ei[i][j]=cei,cei++,sS|=(e[i][j]<<ei[i][j]);
		for(int S=0;S<(1<<n);S++) if(ppc(S)==k)
		{
			int tS=0;
			for(int i=1;i<=n;i++) if((S>>(i-1))&1) for(int j=i+1;j<=n;j++) if((S>>(j-1))&1) tS|=(1<<ei[i][j]);
			st[++cs]=tS,Sst[cs]=S;
		}
		pre[sS]=0,q.push(sS); int rS=sS;
		while(q.size())
		{
			int S=q.front(); q.pop();
			if(ppc(S)>ppc(rS)) rS=S;
			for(int i=pre[S]+1;i<=cs;i++)
			{
				int nS=(S^st[i]);
				if(!pre.count(nS)) pre[nS]=i,q.push(nS);
			}
		}
		report(ppc(rS));
		while(rS!=sS)
		{
			int pi=pre[rS]; vector <int> tv;
			for(int i=1;i<=n;i++) if((Sst[pi]>>(i-1))&1) tv.push_back(i);
			invert(tv),rS^=st[pi];
		}
	}
	else report(n*(n-1)/2);
}
