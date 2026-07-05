#include<bits/stdc++.h>
using namespace std;
const int p=998244353;
vector<int> G[5005];
int siz[5005];
int x[5005];
int len[5005];
int l[5005];
long long ans=0;
int n;
long long e=1;
long long sum;
long long fpow(long long n,long long k){
	if(k==0) return 1;
	if(k%2) return n*fpow(n,k-1)%p;
	long long t=fpow(n,k/2);
	return t*t%p;
}
void dfs(int u,int fa){
	siz[u]=1;
	int cnt=l[u];
	int num=0,idx=0;
	len[u]=1;
//	cout<<u<<' '<<l[u]<<'\n';
	for(auto v:G[u]){
		if(v==fa) continue;
		dfs(v,u);
		siz[u]+=siz[v];
		num+=len[v];
		if(x[cnt++]){
			len[u]=len[v]+1;
			idx=v;
		}
		else sum+=siz[v];
	}
	if(num) e=(e*(len[idx]*fpow(num,p-2))%p)%p;
}
void dfs1(int d){
	if(d==n+1){
		dfs(1,0);
//		for(int i=1;i<=n;i++) cout<<x[i]<<' ';
//		cout<<'\n';
//		cout<<e<<' '<<sum<<'\n';
		ans=(ans+(e*sum%p))%p;
		e=1,sum=0;
	}
	if(l[d]==l[d+1]) dfs1(d+1);
	for(int i=l[d];i<l[d+1];i++){
		x[i]=1;
		dfs1(d+1);
		x[i]=0;
	}
}
int main(){
	freopen("recollect.in","r",stdin);
	freopen("recollect.out","w",stdout);
	int c,T;
	cin>>c>>T;
	while(T--){
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			G[u].push_back(v);
			G[v].push_back(u);
		}
		l[1]=1;
		for(int i=2;i<=n+1;i++){
			l[i]=l[i-1]+G[i-1].size()-(i!=2);
//			cout<<i<<' '<<l[i]<<'\n';
		}
		dfs1(0);
		cout<<ans<<'\n';
		ans=sum=0;
		e=1;
		for(int i=1;i<=n;i++){
			siz[i]=x[i]=len[i]=l[i]=0;
			G[i].clear();
		}
	}
}
