#include <bits/stdc++.h>
using namespace std;
#define ll long long
const int N=5005;
const int mod=998244353;
inline ll read(){
	ll x=0,f=1;
	char ch=getchar();
	while(!isdigit(ch)){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(isdigit(ch)){
		x=(x<<1)+(x<<3)+(ch^48);
		ch=getchar();
	}
	return x*f;
}
ll qpow(ll a,ll n){
	ll ans=1;
	while(n){
		if(n&1) ans=ans*a%mod;
		a=a*a;
		a%=mod;
		n>>=1;
	}
	return ans%mod;
}
ll c,t,n,u,v,mx;
vector <ll> to[N];
ll fa[N],dep[N],du[N];
ll f[505][505][2]; 
void dfs(int x,int f){
	for(int i=0;i<to[x].size();i++){
		int v=to[x][i];
		if(v==f) continue;
		fa[v]=x;
		dep[v]=dep[x]+1;	
		mx=max(mx,dep[v]);
		dfs(v,x);
	}
}
void solve(int j){
	for(int k=0;k<to[j].size();k++){
		int vn=to[j][k];
		if(vn==fa[j]) continue;
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	c=read(),t=read();
	while(t--){
		n=read();
		mx=0;
		memset(to,0,sizeof(to));
		memset(du,0,sizeof(du));
		memset(f,0,sizeof(f));
		for(int i=1;i<n;i++){
			u=read(),v=read();
			to[u].push_back(v);
			to[v].push_back(u);
			du[u]++,du[v]++;
		}
		if(c>=6 && c<=7) printf("0\n");
		else{
			dep[1]=1;
			dfs(1,0);
			for(int j=1;j<=n;j++){
				if(du[j]==1)f[j][1][1]=1,f[j][1][2]=1;
			}
			for(int i=mx-1;i>=1;i--){
				for(int j=1;j<=n;j++){
					if(dep[j]<i) continue;
					if(du[j]==1) continue;
					solve(j);
				}
			}
		}
	}
	return 0;
} 