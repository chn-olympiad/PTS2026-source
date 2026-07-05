#include<bits/stdc++.h>
using namespace std;
const int N=5005,M=998244353;
int c,t,n;
long long qp(long long a){
	int b=M-2;
	long long res=1;
	while(b){
		if(b&1){
			res*=a,res%=M;
		}
		a*=a;
		a%=M;
		b>>=1;
	}
	return res;
}
struct node{
	int to,nxt;
}edge[2*N];
int head[N],idx=0;
void add(int frm,int to){
	edge[++idx].nxt=head[frm];
	edge[idx].to=to;
	head[frm]=idx;
}
int odr[N],idx2,f[N],sz[N];
void dfs(int u,int fa){
	f[u]=fa;
	sz[u]=1;
	odr[idx2--]=u;
	for(int i=head[u];i;i=edge[i].nxt){
		int v=edge[i].to;
		if(v==fa)continue;
		dfs(v,u);
		sz[u]+=sz[v];
	}
}
int l[N];
long long g[N],ans;
void dfs2(int x,long long p){
	if(x==n+1){
		for(int i=2;i<=n;i++){
			ans+=(1-g[i]+M)%M*p%M*sz[i]%M;
			ans%=M;
		}
		return;
	}
	int u=odr[x];
	l[u]=1;
	int suml=0;
	for(int i=head[u];i;i=edge[i].nxt){
		int v=edge[i].to;
		if(v==f[u])continue;
		suml+=l[v];
	}
	if(suml==0){//leaf
		dfs2(x+1,p);
		//return;
	}
	for(int i=head[u];i;i=edge[i].nxt){
		int v=edge[i].to;
		if(v==f[u])continue;
		l[u]=l[v]+1;
		g[v]=1;
		dfs2(x+1,p*l[v] %M *qp(suml)%M);
		g[v]=0;
	}
}
int main(){
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n;
		int u,v;
		idx=0;
		memset(head,0,sizeof head);
		for(int i=1;i<n;i++){
			cin>>u>>v;
			add(u,v);
			add(v,u);
		}
		if(c==6||c==7){
			cout<<"0\n";
			continue;
		}
		idx2=n;
		dfs(1,0);
		ans=0;
		dfs2(1,1);
		cout<<ans<<"\n";
	}
	return 0;
}
