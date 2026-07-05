#include<bits/stdc++.h>
#define Mod 998244353
#define ll long long
#define N 5050

using namespace std;
ll read(){
	ll x=0,f=1;char c=getchar();
	while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
	while(c>='0'&&c<='9'){x=x*10+c-'0';c=getchar();}
	return x*f;
}
struct node{
	ll fz,fm;
}fs[N],ans[N];
ll c,t,n;
ll f[N],sz[N],tp[N],un[N];
ll son[N],dep[N];
vector<ll>v[N];
void add(ll x,ll y){
	v[x].push_back(y);
	v[y].push_back(x);
}
void dfs1(ll u,ll fa){
	dep[u]=dep[f[u]=fa]+1,sz[u]=1;
	for(auto g:v[u]){
		if(g==f[u])continue;
		dfs1(g,u); 
		sz[u]+=sz[g];
		if(sz[g]>sz[son[u]])son[u]=g;
	}
}
void dfs2(ll u,ll top){
	tp[u]=top,un[top]=u;
	if(son[u])dfs2(son[u],top);
	for(auto g:v[u])if(g!=f[u]&&g!=son[u])dfs2(g,g);
}
node jiafa(node x,node y){
	if(x.fz==0&&x.fm==0)return y;
	if(y.fz==0&&y.fm==0)return x;
	else{
		ll fz1=x.fz*y.fm+x.fm*y.fz,fm1=x.fm*y.fm;
		ll gcd=__gcd(fz1,fm1);
		return {fz1/gcd,fm1/gcd};
	}
}
node jianfa(node x,node y){
	ll fz1=x.fz*y.fm-x.fm*y.fz,fm1=x.fm*y.fm;
	ll gcd=__gcd(fz1,fm1);
	return {fz1/gcd,fm1/gcd};
}
void dfs3(ll u){
	ll ans=0;
	for(auto g:v[u]){
		if(g==f[u])continue;
		dfs3(g);
		ans+=fs[g].fz=dep[un[tp[g]]]-dep[u];
	}
	for(auto g:v[u]){
		if(g!=f[u]){
			fs[g].fm=ans;
			ll res=__gcd(fs[g].fz,fs[g].fm);
			fs[g].fz/=res;
			fs[g].fm/=res;
		}
	}
}
void dfs4(ll u){
	for(auto g:v[u]){
		if(g==f[u])continue;
		ans[g]=jiafa(ans[u],jianfa(node{1,1},fs[g]));
		dfs4(g);
	}
} 
ll ksm(ll a,ll b){
	ll res=1;
	while(b){
		if(b&1){
			res*=a;
			res%=Mod;
		}
		a*=a;
		a%=Mod;
		b>>=1;
	}
	return res;
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=read(),t=read();
	while(t--){
		n=read();
		bool flag=0;
		for(int i=1;i<=n-1;i++){
			ll l=read(),r=read();
			add(l,r);
			if(r!=l+1)flag=1;
		}
		if(!flag){
			cout<<0<<"\n";
			continue;
		}
		dfs1(1,0);
		dfs2(1,1);
		dfs3(1);
		dfs4(1);
		node kans={0,0};
		for(int i=1;i<=n;i++)kans=jiafa(kans,ans[i]);
		ll ka=ksm(kans.fm,Mod-2)%Mod,kan=kans.fz%Mod;
		cout<<ka*kan%Mod<<"\n";
		for(int i=1;i<=n;i++)son[i]=dep[i]=fs[i].fz=fs[i].fm=0;
		for(int i=1;i<=n;i++)v[i].clear();
	}
	return 0;
}
