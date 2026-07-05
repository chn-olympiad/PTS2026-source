#include<bits/stdc++.h>
using namespace std;bool Mbe;
namespace MAOJUN{

const int N=1e5+5;
int cid,n,m;
const int E=N<<1;
int tt,hd[N],to[E],ns[E];
inline void Add(int u,int v){to[++tt]=v;ns[tt]=hd[u];hd[u]=tt;}

namespace SLV1{
	int R,d[N];
	inline int f(int x,int y){
		if(x==y)return 1;
		if(x==R||y==R)return 2;
		return 3;
	}
	inline void slv(){
		for(int u=1;u<=n;u++)
			for(int i=hd[u];i;i=ns[i])d[u]++;
		R=1;while(d[R]!=n-1)R++;
		for(int s,t,ox,oy,r;m--;){
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			vector<int>A,B;
			if(s==t)A=vector<int>({s});
			else if(s==R||t==R)A=vector<int>({s,t});
			else A=vector<int>({s,R,t});
			B=A;
			if(!ox)A=vector<int>({s});
			if(!oy)B=vector<int>({t});
			int as=0;
			for(int i:A)for(int j:B)as+=f(i,j)<=r;
			printf("%d\n",as);
		}
	}
}
namespace SLV2{
	int lg[N],st[20][N],dc,dn[N],bk[N],dp[N];
	void df1(int u,int f){
		dp[u]=dp[f]+1;bk[dn[u]=++dc]=u;st[0][dc]=dn[f];
		for(int i=hd[u];i;i=ns[i]){
			int v=to[i];if(v==f)continue;df1(v,u);
		}
	}
	inline int LCA(int u,int v){
		if(u==v)return u;u=dn[u];v=dn[v];if(u>v)swap(u,v);
		u++;int k=lg[v-u+1];return bk[min(st[k][u],st[k][v-(1<<k)+1])];
	}
	inline int DIS(int u,int v){return dp[u]+dp[v]-2*dp[LCA(u,v)]+1;}
	inline void slv(){
		for(int i=2;i<=n;i++)lg[i]=lg[i>>1]+1;
		df1(1,0);
		for(int k=1;1<<k<=n;k++)for(int i=1;i+(1<<k)-1<=n;i++)
			st[k][i]=min(st[k-1][i],st[k-1][i+(1<<k-1)]);
		for(int s,t,ox,oy,r;m--;){
			scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
			if(ox&&oy)printf("%d\n",DIS(s,t));
			else printf("%d\n",ox||oy||s==t);
		}
	}
}
basic_string<int>A[N];int dp[N],ds[N];
inline bool cmp(int i,int j){return A[i]>A[j];}
void df1(int u,int f){
	dp[u]=dp[f]+1;ds[u]=0;
	vector<int>G;
	for(int i=hd[u];i;i=ns[i]){
		int v=to[i];if(v==f)continue;
		df1(v,u);ds[u]=max(ds[u],ds[v]+1);G.emplace_back(v);
	}
	sort(G.begin(),G.end(),[&](int i,int j){return cmp(i,j);});A[u].clear();
	A[u]+=0;for(int v:G)for(int i:A[v])A[u]+=i+1;
}
inline void main(){
	scanf("%d%d",&cid,&n);
	for(int i=1,u,v;i<n;i++){scanf("%d%d",&u,&v);Add(u,v);Add(v,u);}
	scanf("%d",&m);
	if(cid==1)return SLV1::slv();
	if(cid==2)return SLV2::slv();
	for(int s,t,ox,oy,r;m--;){
		scanf("%d%d%d%d%d",&s,&t,&ox,&oy,&r);
		assert(ox==0&&oy==0);
		df1(s,0);int as=1;
		for(int i=1;i<=n;i++)as+=cmp(i,t);
		printf("%d\n",as<=r);
	}
}

}bool Med;int main(){
#ifdef IO
	freopen("C/industry9.in","r",stdin);
	freopen(".out","w",stdout);
#endif
#ifdef TM
	atexit([]{fprintf(stderr,"%.lfms\n%lfMB\n",clock()*1000./CLOCKS_PER_SEC,(&Mbe-&Med)/1024./1024);});
#else
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
#endif
	MAOJUN::main();
	return 0;
}