#include<bits/stdc++.h>
#define IL inline
#define mp make_pair
#define pb push_back
#define rpt(a,b,c) for(int a=b;a<=c;a++)
#define tpr(a,b,c) for(int a=b;a>=c;a--)
using namespace std;
typedef long long LL;
typedef array<int,2> ar2;
const int N=1e5+10;
int cid,n,m,u[N],v[N],op1[N],op2[N],w[N];
vector<int> e[N];

int fa[N],dep[N];
int dfn[N],cntn;
void finit(int u,int pre){
	fa[u]=pre,dep[u]=dep[pre]+1,dfn[u]=++cntn;
	for(auto v:e[u])if(v!=pre)finit(v,u);
}
namespace ST{
	int st[N][21];
	IL int cmp(int x,int y){return dep[x]<dep[y]?x:y;}
	void stinit(){
		rpt(i,1,n)st[dfn[i]][0]=i;
		rpt(j,1,20)rpt(i,1,n-(1<<j)+1)
			st[i][j]=cmp(st[i][j-1],st[i+(1<<(j-1))][j-1]);
	}
	IL int gmn(int l,int r){
		int k=log2(r-l+1);
		return cmp(st[l][k],st[r-(1<<k)+1][k]);
	}
	IL int lca(int u,int v){
		if(u==v)return u;
		if((u=dfn[u])>(v=dfn[v]))swap(u,v);
		return fa[gmn(u+1,v)];
	}
	IL int dis(int u,int v){return dep[u]+dep[v]-2*dep[lca(u,v)];}
}using namespace ST;

void gp(vector<int> &V,int u,int v){
	vector<int> A;
	V.clear();
	while(u!=v){
		if(dep[u]>dep[v])V.pb(u),u=fa[u];
		else A.pb(v),v=fa[v];
	}
	V.pb(u),reverse(A.begin(),A.end());
	for(auto i:A)V.pb(i);
}
namespace sola{
	int gval(int x,int y){
		if(x==y)return 1;
		if(e[x].size()==1&&e[y].size()==1)return 3;
		return 2;
	}
	void solve(){
		rpt(i,1,m){
			vector<int> P;
			gp(P,u[i],v[i]);
			int ans=0;
			if(op1[i]&&op2[i])for(auto x:P)for(auto y:P)ans+=gval(x,y)<=w[i];
			else if(op1[i])for(auto x:P)ans+=gval(x,v[i])<=w[i];
			else if(op2[i])for(auto y:P)ans+=gval(u[i],y)<=w[i];
			else ans+=gval(u[i],v[i])<=w[i];
			printf("%d\n",ans);
		}
	}
}
namespace solb{
	void solve(){
		rpt(i,1,m){
			if(op1[i]&&op2[i])printf("%d\n",dis(u[i],v[i])+1);
			else printf("%d\n",int(op1[i]||op2[i]||u[i]==v[i]));
		}
	}
}
namespace soln2log{
	const int K=2010;
	int f[K][K],val[K];
	vector<int> sub[K];
	IL bool cmp(int x,int y){
		int k=min(sub[x].size(),sub[y].size());
		rpt(i,0,k-1)if(sub[x][i]!=sub[y][i])return sub[x][i]>sub[y][i];
		return sub[x].size()<sub[y].size();
	}
	IL bool areq(int x,int y){
		if(sub[x].size()!=sub[y].size())return 0;
		int k=sub[x].size();
		rpt(i,0,k-1)if(sub[x][i]!=sub[y][i])return 0;
		return 1;
	}
	int mx[K];
	void mxinit(int u,int pre){
		mx[u]=1,fa[u]=pre;
		for(auto v:e[u])if(v!=pre)mxinit(v,u),mx[u]=max(mx[u],mx[v]+1);
	}
	vector<int> vid[K];
	void solve(){
		rpt(rt,1,n){
			mxinit(rt,0);
			rpt(i,1,n)vid[i].clear(),sub[i].clear();
			rpt(i,1,n)vid[mx[i]].pb(i);
			int now=n-vid[1].size()+1;
			for(auto x:vid[1])val[x]=now;
			rpt(i,2,n)if(vid[i].size()){
				for(auto x:vid[i]){
					for(auto y:e[x])if(y!=fa[x])sub[x].pb(val[y]);
					sort(sub[x].begin(),sub[x].end(),[](int x,int y){return x<y;});
				}
				sort(vid[i].begin(),vid[i].end(),cmp);
				int k=vid[i].size(),pre=0;
				rpt(x,0,k-1)if(x==k-1||!areq(vid[i][x],vid[i][x+1])){
					now-=x-pre+1;
					rpt(y,pre,x)val[vid[i][y]]=now;
					pre=x+1;
				}
			}
			rpt(i,1,n)f[rt][i]=val[i];
		}
		
		finit(1,0);
		rpt(i,1,m){
			vector<int> P;
			gp(P,u[i],v[i]);
			int ans=0;
			if(op1[i]&&op2[i])for(auto x:P)for(auto y:P)ans+=f[x][y]<=w[i];
			else if(op1[i])for(auto x:P)ans+=f[x][v[i]]<=w[i];
			else if(op2[i])for(auto y:P)ans+=f[u[i]][y]<=w[i];
			else ans+=f[u[i]][v[i]]<=w[i];
			printf("%d\n",ans);
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	
	scanf("%d%d",&cid,&n);
	rpt(i,2,n)scanf("%d%d",&u[0],&v[0]),e[u[0]].pb(v[0]),e[v[0]].pb(u[0]);
	finit(1,0),stinit();
	
	scanf("%d",&m);
	rpt(i,1,m)scanf("%d%d%d%d%d",&u[i],&v[i],&op1[i],&op2[i],&w[i]);
	if(cid==1)sola::solve();
	else if(cid==2)solb::solve();
	else soln2log::solve();
	return 0;
}

