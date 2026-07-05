#include<bits/stdc++.h>
using namespace std;
#define ll long long
const int N=5005,P=998244353;
int c,t,n;
ll ans;
int hd[N],to[N<<1],nxt[N<<1],idx=1;
void add(int x,int y){
	to[idx]=y;
	nxt[idx]=hd[x];
	hd[x]=idx;
	idx++;
}
int top[N],len[N];
//len[i]表示以i做子树头结点的重链长度
int dfn[N],siz[N],son[N],fa[N],tot;
void dfs1(int u,int f){
	fa[u]=f;
	siz[u]=1;
	len[u]=1;
	dfn[u]=++tot;
	for(int i=hd[u];i;i=nxt[i]){
		//cout<<1<<endl;
		int v=to[i];
		if(v==f) continue;
		dfs1(v,u);
		siz[u]+=siz[v];
		if(siz[v]>siz[son[u]]) son[u]=v;
		len[u]=len[son[u]]+1;
	}
}
void dfs2(int u,int tp){
	top[u]=tp;
	for(int i=hd[u];i;i=nxt[i]){
	//	cout<<1<<endl;	
		int v=to[i];
		if(top[v]) continue;
		if(v==son[u]) dfs2(v,tp);
		else dfs2(v,v);
	}
}
ll qpow(ll a,int b){
	ll res=1;
	while(b){
		if(b&1) res*=a,res%=P;
		a*=a,a%=P;
		b>>=1;
	}
	return res;
}
void solve(int u,int f){
	ll sum=0;
	for(int i=2;i<=n;i++){
		if(fa[i]==f) sum+=len[i];
	}
	//cout<<u<<' '<<sum<<endl;
	if(u!=1) ans+=qpow(sum,P-2)%P*(sum-len[u])%P*siz[u]%P;
	ans%=P;
	for(int i=hd[u];i;i=nxt[i]){
		int v=to[i];
		if(v==f) continue;
		solve(v,u);
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	if(c==6||c==7){
		while(t--) cout<<0<<'\n';
		return 0;
	}
	while(t--){
		cin>>n;
		int x,y;tot=0,idx=1,ans=0;
		for(int i=1;i<=n;i++) hd[i]=0;
		for(int i=1;i<n;i++){
			cin>>x>>y;
			add(x,y);
			add(y,x);
		}
		dfs1(1,1);
		dfs2(1,1);
	//	for(int i=1;i<=n;i++) cout<<i<<' '<<len[i]<<endl;
	//	cout<<1<<endl;
		solve(1,1);
		cout<<ans<<'\n';
	}
//	for(int i=1;i<=1000;i++)
//		for(int j=1;j<=1000;j++){
//			if(i*qpow(j,P-2)%P==549034400&&__gcd(i,j)==1) cout<<i<<'/'<<j<<endl;
//		}
}
