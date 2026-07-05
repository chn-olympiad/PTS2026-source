#include "bits/stdc++.h"
using namespace std;
typedef long long ll1;
const int N=3e5+5;
#define pii pair<int,int>
#define fir first
#define sec second
#define mkp make_pair
vector<int>e[N];
int n,CT,q,S,T,OPT1,OPT2,LIM;
int mxdep[N],d[N],fa[N],sz[N],hs[N],tp[N],dfn[N],mxd[N],dfns[N],tdfn=0;
void dfs1(int u,int Fa,int D){
	mxdep[u]=d[u]=D,fa[u]=Fa,sz[u]=1,hs[u]=0;
	for(auto v:e[u])if(v!=Fa){
		dfs1(v,u,D+1),sz[u]+=sz[v];
		mxdep[u]=max(mxdep[u],mxdep[v]);
		if(sz[v]>sz[hs[u]])hs[u]=v;
	}
}
void dfs2(int u,int Top){
	dfn[u]=++tdfn,dfns[tdfn]=u,tp[u]=Top;
	if(hs[u])dfs2(hs[u],Top);
	for(auto v:e[u])if(v!=fa[u]&&v!=hs[u]){
		dfs2(v,Top+1);
	}
	mxd[u]=tdfn;
}
int f[N],totid=0;
int tmp1[N],ct1,tmp2[N],ct2;
bool cmp(int x,int y){
	ct1=ct2=0;
	for(auto v:e[x])if(v!=fa[x])tmp1[++ct1]=f[v];
	for(auto v:e[y])if(v!=fa[y])tmp2[++ct2]=f[v];
	sort(tmp1+1,tmp1+ct1+1),sort(tmp2+1,tmp2+ct2+1);
	reverse(tmp1+1,tmp1+ct1+1),reverse(tmp2+1,tmp2+ct2+1);
	tmp1[ct1+1]=tmp2[ct2+1]=0;
	int lcp=0;
	for(lcp=1;lcp<=ct1&&lcp<=ct2&&tmp1[lcp]==tmp2[lcp];lcp++);
	return tmp1[lcp]<tmp2[lcp];
}
int cmp1(int x,int y){
	ct1=ct2=0;
	for(auto v:e[x])if(v!=fa[x])tmp1[++ct1]=f[v];
	for(auto v:e[y])if(v!=fa[y])tmp2[++ct2]=f[v];
	sort(tmp1+1,tmp1+ct1+1),sort(tmp2+1,tmp2+ct2+1);
	reverse(tmp1+1,tmp1+ct1+1),reverse(tmp2+1,tmp2+ct2+1);
	tmp1[ct1+1]=tmp2[ct2+1]=0;
	int lcp=0;
	for(lcp=1;lcp<=ct1&&lcp<=ct2&&tmp1[lcp]==tmp2[lcp];lcp++);
	if(tmp1[lcp]<tmp2[lcp])return 1;
	if(tmp2[lcp]<tmp1[lcp])return 2;
	return 0;
}
vector<int>pnts[N];
int a[N],tot,cnt[N];
int RK[5005][5005];
void init(int root){
	dfs1(root,0,0),tdfn=0,dfs2(root,root);
	for(int i=0;i<=n;i++)pnts[i].clear();
	for(int i=1;i<=n;i++)pnts[mxdep[i]-d[i]].emplace_back(i);
	totid=0;
	for(int nw=0;nw<=mxdep[root];nw++){
		tot=0;
		for(auto x:pnts[nw])a[++tot]=x;
		stable_sort(a+1,a+1+tot,cmp);
		f[a[1]]=++totid;
		for(int i=2;i<=tot;i++){
			f[a[i]]=cmp1(a[i-1],a[i])==0?totid:++totid;
		}
	}
	for(int i=1;i<=n;i++)cnt[i]=0;
	for(int i=1;i<=n;i++)cnt[f[i]]++;
	for(int i=n-1;i;i--)cnt[i]+=cnt[i+1];
	for(int i=1;i<=n;i++)f[i]=1+cnt[f[i]+1];
	for(int i=1;i<=n;i++){
		RK[root][i]=f[i];
	}
}
void work2000(){
	for(int i=1;i<=n;i++)init(i);
	while(q--){
		scanf("%d%d%d%d%d",&S,&T,&OPT1,&OPT2,&LIM);
		int Ans=bool(RK[S][T]<=LIM);
		printf("%d\n",Ans);
	}
}
int ch[N],tch=0;
int px[N],tx=0,py[N],ty=0;
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&CT,&n);
	for(int i=1;i<=n;i++)e[i].clear();
	for(int i=1,u,v;i<n;i++){
		scanf("%d%d",&u,&v);
		e[u].emplace_back(v);
		e[v].emplace_back(u);
	}
	scanf("%d",&q);
	dfs1(1,0,0),dfs2(1,1);
	if(CT>=5&&CT<=8){
		work2000();
		return 0;
	}
	if(CT==1){
		int MID=0;
		for(int i=1;i<=n;i++){
			if(e[i].size()==n-1)MID=i;
		}
		while(q--){
			scanf("%d%d%d%d%d",&S,&T,&OPT1,&OPT2,&LIM);
			tch=0;
			int u=S,v=T;
			if(d[u]<d[v])swap(u,v);
			while(d[u]>d[v]){
				ch[++tch]=u;
				u=fa[u];
			}
			tx=0,ty=0;
			if(OPT1)
				for(int i=1;i<=tch;i++)px[++tx]=ch[i];
			else px[tx=1]=S;
			if(OPT2)
				for(int i=1;i<=tch;i++)py[++ty]=ch[i];
			else py[ty=1]=T;
			ll1 Ans=0;
			for(int i=1;i<=tx;i++)
			for(int j=1;j<=ty;j++){
				int x=px[i],y=py[j];
				if(x==y)Ans++;
				else if(x==MID){
					Ans+=(LIM>1);
				}else{
					if(y==MID){
						Ans+=(LIM>1);
					}else{
						Ans+=(LIM>2);
					}
				}
			}
			printf("%lld\n",Ans);
		}
		return 0;
	}
	return 0;
}
