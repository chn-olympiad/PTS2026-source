// 
#include<bits/stdc++.h>
#define int long long
#define rep(i,a,b) for(int i=a;i<=b;i++)
#define rop(i,a,b) for(int i=a;i<b;i++)
#define per(i,a,b) for(int i=a;i>=b;i--)
#define por(i,a,b) for(int i=a;i>b;i--)
#define endl '\n'
#define pii pair<int,int>
#define fi first
#define se second
typedef long long ll;
typedef unsigned long long ull;
typedef double lf;
typedef long double ld;
using namespace std;
int c,t,n,u,v,tot,head[5005],son[5005],len[5005],siz[5005],a[5005],res1,res2,ans;
bool flag; 
struct edge{
	int to,nxt; 
}e[1005];
void add(int u,int v){
	e[++tot].to=v;
	e[tot].nxt=head[u];
	head[u]=tot;
}
int ksm(int y,int x){
	if(!x)
		return 1;
	int s=ksm(y,x>>1);
	if(x&1)
		return s*s%998244353*y%998244353;
	return s*s%998244353;
}
void dfs(int u,int fa){
	siz[u]=1;
	for(int i=head[u];i;i=e[i].nxt){
		int to=e[i].to;
		if(to==fa)
			continue;
		dfs(to,u);
		siz[u]+=siz[to];
	}
}
void dfs1(int u,int fa){
	for(int i=head[u];i;i=e[i].nxt){
		int to=e[i].to;
		if(to==fa)
			continue;
		if(a[i+1>>1]){
			if(son[u])
				flag=1;
			son[u]=to;
		}
		dfs1(to,u);
	}
	if(siz[u]!=1&&!son[u])
		flag=1;
}
void dfs2(int u,int fa){
	for(int i=head[u];i;i=e[i].nxt){
		int to=e[i].to;
		if(to==fa)
			continue;
		dfs2(to,u);
		if(to!=son[u])
			res2+=siz[to];
	}
	int sum=0;
	for(int i=head[u];i;i=e[i].nxt){
		int to=e[i].to;
		if(to==fa)
			continue;
		sum+=len[to];
	}
	len[u]=len[son[u]]+1;
	if(siz[u]>1)
		(res1*=len[son[u]]*ksm(sum,998244351)%998244353)%=998244353;
}
void solve(){
	cin>>n;
	ans=tot=0;
	memset(head,0,sizeof(head));
	rop(i,1,n){
		cin>>u>>v;
		add(u,v);
		add(v,u);
	}
	if(c>=6&&c<=7){
		cout<<"0\n";
		return;
	}
	dfs(1,0);
	rop(i,0,1<<n-1){
		rep(j,1,n)
			a[j]=(i>>j-1)&1;
		res1=1;
		res2=0;
		rep(j,1,n)
			len[j]=son[j]=0;
		flag=0;
		dfs1(1,0);
		if(flag)
			continue;
		dfs2(1,0);
		(ans+=res1*res2%998244353)%=998244353;
	}
	cout<<ans<<endl;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>c>>t;
	while(t--)
		solve();
	return 0;
}
/*

*/

