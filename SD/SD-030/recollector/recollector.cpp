#include<iostream>
#define int long long
using namespace std;
const int N=5005,mod=998244353;
int c,T,n,tot,sum;
int q[N],l[N],s[N],head[N],ans[N];
struct Edge{
	int nxt,to;
}edge[N<<1];
void add(int x,int y){
	edge[++tot]={head[x],y};
	head[x]=tot;
}
int ksm(int a,int b){
	int res=1;
	while(b){
		if(b&1) res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
void dfs(int x,int fa){
	for(int i=head[x];i;i=edge[i].nxt){
		int xx=edge[i].to;
		if(xx==fa) continue;
		dfs(xx,x);
		s[x]=(s[x]+q[xx])%mod;
	}
	if(s[x]==0){
		q[x]=1;
		return;
	}
	int res=ksm(s[x],mod-2);
	for(int i=head[x];i;i=edge[i].nxt){
		int xx=edge[i].to;
		if(xx==fa) continue;
		l[xx]=q[xx]*res%mod;
		q[x]=(q[x]+l[xx]*q[xx]%mod)%mod;
	}
	q[x]++;
}
void dfs2(int x,int fa){
	ans[x]=(ans[fa]+(1+mod-l[x]))%mod;
	sum=(sum+ans[x])%mod;
	for(int i=head[x];i;i=edge[i].nxt){
		int xx=edge[i].to;
		if(xx==fa) continue;
		dfs2(xx,x);
	}
} 
void solve(){
	cin>>n;
	for(int i=1;i<=n;i++) q[i]=l[i]=s[i]=head[i]=ans[i]=0;
	tot=sum=0;
	for(int i=1,x,y;i<n;i++){
		cin>>x>>y;
		add(x,y);
		add(y,x);
	}
	dfs(1,0);
	l[1]=1;
	dfs2(1,0);
	cout<<sum<<'\n';
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);	
	cin>>c>>T;
	while(T--) solve();
	return 0;
}
