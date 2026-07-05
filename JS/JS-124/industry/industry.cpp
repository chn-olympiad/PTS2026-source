#include <bits/stdc++.h>
#define ll long long
#define F(i,l,r) for(ll i=l;i<=r;i++)
using namespace std;
ll rd(){ll x=0,f=1;char c=getchar();
	while(!isdigit(c)){if(c=='-')f=-1;c=getchar();}
	while(isdigit(c))x=x*10+c-'0',c=getchar();return x*f;
}
const ll A=1e5+5;
ll n,q;
vector<ll> e[A];
namespace _3{
	vector<ll> g[15];
	bool ok[15][15];
	bool da(ll x,ll y){
		if(ok[x][y])return 1;if(ok[y][x])return 0;
		for(int i=0;i<min(g[x].size(),g[y].size());i++){
			ll u=g[x][i],v=g[y][i];
			if(da(u,v)){ok[x][y]=1;return 1;}
			if(da(v,u)){ok[y][x]=1;return 0;}
		}
		if(g[x].size()>g[y].size())return ok[x][y]=1;
		if(g[x].size()<g[y].size())ok[y][x]=1;
		return 0;
	}
	void bud(ll u,ll f){
		for(ll v:e[u])if(v!=f)g[u].push_back(v),bud(v,u);
		sort(g[u].begin(),g[u].end(),da);
	}
	void sov3(){
		while(q--){
			ll x=rd(),y=rd(),ox=rd(),oy=rd(),r=rd(),cnt=1;
			F(i,1,n)g[i].clear();
			memset(ok,0,sizeof ok);
			bud(x,0);
			F(i,1,n)if(da(i,y))cnt++;
			printf(cnt<=r?"1\n":"0\n");
		}
	}
}
ll de[A],fa[A][22];
void dfs(ll u,ll f){
	de[u]=de[f]+1;
	fa[u][0]=f;F(i,1,20)fa[u][i]=fa[fa[u][i-1]][i-1];
	for(ll v:e[u])if(v!=f)dfs(v,u);
}
ll LCA(ll u,ll v){
	if(de[u]<de[v])swap(u,v);
	for(ll i=20;i>=0;i--)if(de[fa[u][i]]>=de[v])u=fa[u][i];
	if(u==v)return u;
	for(ll i=20;i>=0;i--)if(fa[u][i]!=fa[v][i])u=fa[u][i],v=fa[v][i];
	return fa[u][0];
}
void init(){
	n=rd();
	F(i,2,n){ll x=rd(),y=rd();e[x].push_back(y);e[y].push_back(x);}
	dfs(1,0);
	q=rd();
}
ll dis(ll x,ll y){return de[x]+de[y]-2*de[LCA(x,y)];}
void sov1(){
	ll p=0;
	F(i,1,n)if(e[i].size()>2)p=i;
	while(q--){
		ll x=rd(),y=rd(),ox=rd(),oy=rd(),r=rd();
		if(r>=3)printf("%lld\n",(ox?dis(x,y)+1:1)*(oy?dis(x,y)+1:1));
		else if(r==2){
//			cout<<"B "<<p<<" ";
			if(!ox&&!oy)printf(dis(x,y)==2?"0\n":"1\n");
			else if(!ox&&oy)printf("%lld\n",x==p?dis(x,y)+1:x==y?1:2);
			else if(ox&&!oy)printf("%lld\n",y==p?dis(x,y)+1:x==y?1:2);
			else printf("%lld\n",x==y?1:dis(x,y)==1?4:7);
		}else{
//			cout<<"C "<<p<<" ";
			if(ox&&oy)printf("%lld\n",dis(x,y)+1);
			else printf(ox||oy||x==y?"1\n":"0\n");
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);freopen("industry.out","w",stdout);
//	int c=
	rd();
	init();
	if(n<=2000)_3::sov3();
	else sov1();
	return 0;
}
