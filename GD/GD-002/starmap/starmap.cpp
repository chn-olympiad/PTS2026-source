#include "starmap.h"
#include<bits/stdc++.h>
#define fo(i,l,r) for(int i=(l);i<=(r);++i)
#define fd(i,l,r) for(int i=(l);i>=(r);--i)
#define fu(i,l,r) for(int i=(l);i<(r);++i)
#define pi pair<int,int>
#define eb emplace_back
#define vi vector<int>
#define fi first
#define se second
#define ll long long
using namespace std;
const int N=503,M=250007;
int n,m,k,al;
int e[N][N],deg[N];
void init(int c, int t) {
    return;
}
int cnt;
bitset<N>O[M];
void chg(int k)
{
	cnt++;
	O[cnt].reset();
	fo(i,1,k) O[cnt][i]=1;
	fo(i,1,k) fo(j,i+1,k) e[i][j]^=1,deg[i]^=1,deg[j]^=1;
}
void opr(vi &V)
{
	cnt++;
	O[cnt].reset();
	for(int x:V) O[cnt][x]=1;
}
void chgd(int x,int y)
{
	vi V;
	fo(i,1,n) if(i!=x&&i!=y&&V.size()<k-1) V.eb(i);
	V.eb(x);opr(V);V.pop_back();
	V.eb(y);opr(V);V.pop_back();
	for(int z:V) e[min(x,z)][max(x,z)]^=1;
	for(int z:V) e[min(y,z)][max(y,z)]^=1;
}
int bz[N];
pi ed;
void dfs(int x)
{
	bz[x]=1;
	fo(i,1,n) if(e[x][i]&&!bz[i]) ed={x,i},dfs(i);
}
int pd[N];
vi gt(vi &U,int w)
{
	fo(i,1,n) pd[i]=1;
	for(int x:U) pd[x]=0;
	vi V;
	fo(i,1,n) if(w&&pd[i]) V.eb(i),w--;
	return V;
}
void cir(vi U)
{
//	for(int x:U) printf("%d ",x);
//	printf("\n");
	fu(i,1,U.size()) e[U[i-1]][U[i]]^=1,e[U[i]][U[i-1]]^=1;
	e[U[0]][U.back()]^=1;e[U.back()][U[0]]^=1;
	if(U.size()<=k+2)
	{
		vi V=gt(U,k+2-U.size());
		fu(i,0,U.size())
		{
			int j=(i+1)%U.size();
			vi W=V;
			fu(x,0,U.size()) if(x!=i&&x!=j) W.eb(U[x]);
			opr(W);
		}
	}
	else
	{
		fo(i,0,k+1) if(i!=k-1)
		{
			int j=i==k+1?0:i+1;
			vi W;
			fo(x,0,k+1) if(x!=i&&x!=j) W.eb(U[x]);
			opr(W);
		}
		vi V;
		fo(i,1,k-2) V.eb(U[i]);
		fu(i,k+1,U.size())
		{
			int j=i+1==U.size()?0:i+1;
			vi W=V;W.eb(i);W.eb(j);
			opr(W);
		}
	}
}
int top,st[M];
//void dfs2(int x)
//{
//	top=0;
//	while(1)
//	{
//		if(bz[x])
//		{
//			vi U;
//			while(U.empty()||U.back()!=x) U.eb(st[top]),bz[st[top]]=0,top--;
//			cir(U);
//		}
//		bz[x]=1;st[++top]=x;
//		int ok=0;
//		fo(i,1,n) if(e[x][i]&&i!=st[top-1]){ok=1;x=i;break;}
//		if(!ok) break;
//	}
//}
struct node{
	int x,y,z;
};
vector<node>P;
void dfs2(int x)
{
	st[++top]=x;bz[x]=1;
	fo(i,1,n) if(e[x][i]&&!bz[i])
	{
		if(top==3)
		{
			cir({st[1],st[2],st[3],i});
			bz[st[1]]=bz[st[2]]=bz[st[3]]=0;
			top=0;dfs2(x);
			return;
		}
		else dfs2(i);
	}
	top--;bz[x]=0;
//	vi V;
//	fo(i,1,n) if(e[x][i])
//	{
//		V.eb(i);
//		printf(" %d\n",w);
//		printf("%d %d\n",st[1],st[2]);
//		fo(u,1,n)
//		{
//			fo(v,1,n) printf("%d ",e[u][v]);
//			printf("\n");
//		}
//	}
//	printf("%d %d %d\n",top,st[1],st[2]);
//	for(int i:V) printf("%d ",i);
//	printf("\n");
}
void dfs3(int x)
{
	st[++top]=x;bz[x]=1;
	fo(i,1,n) if(e[x][i]&&!bz[i])
	{
		dfs3(i);
		return;
	}
	if(top==1) top=0;
	else
	{
		P.eb((node){st[1],st[2],st[3]}),top=0;
		e[st[1]][st[2]]^=1;e[st[2]][st[1]]^=1;
		e[st[1]][st[3]]^=1;e[st[3]][st[1]]^=1;
		e[st[2]][st[3]]^=1;e[st[3]][st[2]]^=1;
	}
}
void starmap(int n_, int m_, int k_, int p_, std::vector<int> u_,std::vector<int> v_) {
	n=n_;m=m_;k=k_;
	al=n*(n-1)/2;
	cnt=0;
	fo(i,1,n) deg[i]=0;
	fo(i,1,n) fo(j,i+1,n) e[i][j]=1;
	fu(i,0,m) e[u_[i]][v_[i]]^=1;
	int num=0,sum=0;
	fo(i,1,n) fo(j,i+1,n) deg[i]^=e[i][j],deg[j]^=e[i][j],num^=e[i][j];
	fo(i,1,n) sum+=deg[i];
	sum/=2;
	if(k%4==0)
	{
		report(al-num);
	}
	if(k%4==1)
	{
		if((sum&1)==num) report(al-sum);
		else if(sum) report(al-sum-1);
		else report(al-3);
	}
	if(k%4==2)
	{
		report(al);
	}
	if(k%4==3)
	{
		report(al-sum);
	}
	/*vi W;
	fo(i,1,n) if(deg[i]) W.eb(i);
	if(k%4==2)
	{
		if(num) chg(k);
	}
	else if((sum&1)!=num&&k%4==3)
	{
		chg(k);
	}
	else if((k%4==0?0:(sum&1))!=num)
	{
		vi C;
		if(W.size())
		{
			C.eb(W[0]);C.eb(W[1]);
			fo(i,1,n) if(i!=W[0]&&i!=W[1]){C.eb(i);break;}
			sort(C.begin(),C.end());
		}
		else C={1,2,3};
		e[C[0]][C[1]]^=1;e[C[0]][C[2]]^=1;e[C[1]][C[2]]^=1;
	}
	W.clear();
	fo(i,1,n) if(deg[i]) W.eb(i);
//	for(int x:W) printf("%d ",x);
//	printf("\n");
	if(!(k&1))
	{
		fu(i,0,W.size()) if(i&1) chgd(W[i-1],W[i]);
	}
	else
	{
		fu(i,0,W.size()) if(i&1) e[W[i-1]][W[i]]^=1;
	}
	fo(i,1,n) fo(j,i+1,n) e[j][i]=e[i][j];
//	fo(i,1,n)
//	{
//		fo(j,i+1,n) printf("%d",e[i][j]);
//		printf("\n");
//	}
	vector<pi>G;
	fo(i,1,n) bz[i]=0;
	fo(i,1,n) if(!bz[i])
	{
		ed={0,0};
		dfs(i);
		if(ed.fi) G.eb(ed);
	}
	fu(i,1,G.size()) cir({G[i-1].fi,G[i-1].se,G[i].fi,G[i].se});
//	static int d[N];
//	fo(i,1,n) d[i]=0;
//	fo(i,1,n) fo(j,i+1,n) d[i]^=e[i][j],d[j]^=e[i][j];
//	fo(i,1,n) assert(!d[i]);
//	printf("%d\n",cnt);
	fo(i,1,n) bz[i]=0;
	top=0;
	P.clear();
	fo(i,1,n) dfs2(i);
	fo(i,1,n) dfs3(i);
//	fo(i,1,n) fo(j,i+1,n) assert(!e[i][j]);
	fu(i,0,P.size()) if(i&1)
	{
		cir({P[i-1].x,P[i-1].y,P[i].y,P[i].x});
		cir({P[i].x,P[i-1].x,P[i-1].z,P[i-1].y});
		cir({P[i].x,P[i-1].y,P[i].y,P[i].z});
	}
	fo(i,1,cnt)
	{
		vi V;
		fo(j,1,n) if(O[i][j]) V.eb(j);
//		for(int x:V) printf(" %d",x);
//		printf("\n");
		invert(V);
	}*/
}
