#include<bits/stdc++.h>
#define LL long long
#define rint register int
#define P(i,s,t) for(register int i=s;i<=t;++i)
#define S(i,t,s) for(register int i=t;i>=s;--i)
using namespace std;
const int N=5e3+5,mod=998244353;
LL inv(LL x){
	LL y=mod-2,res=1;
	while(y){
		if(y&1) res=x*res%mod;
		x=x*x%mod,y>>=1;
	}
	return res;
}


bool ta;
int n,x,y;
int nxt[N<<1],to[N<<1],head[N],cnt;
int mp[N],BFN,fa[N],q[N],h,t;
LL val[N],sum[N],siz[N],ans;

void bfs(){
	q[h=t=0]=1;
	while(h<=t){
		rint u=q[h++];
		mp[++BFN]=u;
		for(rint i=head[u];i;i=nxt[i]) if(fa[u]!=to[i])
			fa[to[i]]=u,q[++t]=to[i];
	}
}
void dfs(int x,LL y,LL z){
	if(x==0){
		ans=(ans+y*z%mod)%mod;
		return ;
	}
	int u=mp[x];
	siz[fa[u]]+=siz[u];
	if(siz[u]==1){
		sum[fa[u]]++;
		dfs(x-1,y,z);
		sum[fa[u]]--;
		siz[fa[u]]-=siz[u];
		return ;
	}
	z=z*inv(sum[u])%mod;
	for(rint i=head[u];i;i=nxt[i]) if(fa[u]!=to[i]){
		val[u]=val[to[i]]+1;
		sum[fa[u]]+=val[u];
		dfs(x-1,y+siz[u]-1-siz[to[i]],z*val[to[i]]%mod);
		sum[fa[u]]-=val[u];
	}
	siz[fa[u]]-=siz[u];
		
}

void solve(){
	ta=1,ans=BFN=0;
	memset(nxt,0,sizeof(nxt)),memset(head,0,sizeof(head));
	
	cin>>n,val[n]=siz[n]=1;
	P(i,1,n-1){
		val[i]=siz[i]=1,cin>>x>>y,
		nxt[++cnt]=head[x],to[cnt]=y,head[x]=cnt,
		nxt[++cnt]=head[y],to[cnt]=x,head[y]=cnt;
		if(x!=i||y!=i+1) ta=0;
	}
	
	if(ta){
		cout<<"0\n";
		return ;
	}
	bfs();
	dfs(n,0,1);
	cout<<ans<<'\n';
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	int C,T;
	cin>>C>>T;
	while(T--) solve();
	return 0;
}
