#include<bits/stdc++.h>
#define pb emplace_back
using namespace std;
const int N=5005,mod=998244353;
inline void add(int &x,int y){x+=y,x>=mod&&(x-=mod);}
inline int mul(int x,int y){return 1ll*x*y%mod;}
inline int qp(int x,int k){
	int res=1;
	while(k){
		if(k&1)res=mul(res,x);
		x=mul(x,x);k>>=1;
	}
	return res;
}
vector<int> E[N];
int c,T,n,inv[N],len[N],dp[N][N],fa[N],F[N],tag[N],G[N],siz[N],tmp[20][N],buc[N];
int st[N],top;
void ins(int k,int &s){
	for(int i=0;i<=len[k]+s;++i)buc[i]=0;
	for(int i=1;i<=len[k];++i)
		for(int j=0;j<=s;++j)
			add(buc[i+j],mul(dp[k][i],F[j]));
	s+=len[k];
	for(int i=0;i<=s;++i)F[i]=buc[i];
}
inline void solve(int l,int r,int d=0,int s=0){
	if(l==r){
		int k=st[l];
		for(int i=1;i<=len[k];++i)
			for(int j=0;j<=s;++j){
				int p=mul(F[j],mul(i,mul(dp[k][i],inv[j+i])));
				add(dp[fa[k]][i+1],p),add(G[k],mod-p);
			}
		return ;
	}
	int mid=((l+r)>>1),ns=s;
	for(int i=0;i<=s;++i)tmp[d][i]=F[i];
	for(int i=mid+1;i<=r;++i)ins(st[i],ns);
	solve(l,mid,d+1,ns);
	ns=s;
	for(int i=0;i<=s;++i)F[i]=tmp[d][i];
	for(int i=l;i<=mid;++i)ins(st[i],ns);
	solve(mid+1,r,d+1,ns);
	for(int i=0;i<=s;++i)F[i]=tmp[d][i];
}
void dfs(int u){
	len[u]=siz[u]=1;
	for(int v:E[u])if(v!=fa[u]){
		fa[v]=u,dfs(v),siz[u]+=siz[v];
		len[u]=max(len[u],len[v]+1);
	}
	top=0;int slen=0;
	for(int v:E[u])if(v!=fa[u])st[++top]=v,slen+=len[v];
	if(!top){
		dp[u][1]=1;
		return ;
	}
	solve(1,top);
}
void Mysolve(){
	cin>>n;
	for(int i=1,x,y;i<n;++i)
		cin>>x>>y,E[x].pb(y),E[y].pb(x);
	dfs(F[0]=1);int ans=0;
	for(int i=2;i<=n;++i)
		add(G[i],1),add(ans,mul(siz[i],G[i]));
	for(int i=1;i<=n;++i)
		E[i].clear(),tag[i]=G[i]=0,fill(dp[i]+1,dp[i]+len[i]+1,0);
	cout<<ans<<'\n';
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	for(int i=1;i<=5000;++i)inv[i]=qp(i,mod-2);
	cin>>c>>T;
	while(T--)Mysolve();
	return 0;
}