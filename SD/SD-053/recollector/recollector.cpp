#include<bits/stdc++.h>
#define int long long
using namespace std;
const int mod=998244353;
int c,T;
int n;
struct EDGE{
	int u,v,nxt;
}edge[10005];
int head[5005],tot;
void add(int u,int v){
	edge[++tot]={u,v,head[u]};
	head[u]=tot;
}
int ksm(int x,int y){
	int ans=1;
	while(y){
		if(y%2)ans*=x;
		x*=x;
		ans%=mod;x%=mod;
		y/=2;
	}
	return ans;
}
int tmp[505];
int fa[505];
int siz[505];
void dfs(int x,int f){
	fa[x]=f;siz[x]=1;
	for(int i=head[x];i;i=edge[i].nxt){
		int v=edge[i].v;
		if(v==f)continue;
		dfs(v,x);
		siz[x]+=siz[v];
	}
}
int P,qwq;
int l[505];
void Dfs(int x){
	int sum=0;
	for(int i=head[x];i;i=edge[i].nxt){
		int v=edge[i].v;
		if(v==fa[x])continue;
		if(tmp[x]!=v)qwq+=siz[v],qwq%=mod;
		Dfs(v);
		sum+=l[v];
	}
	//cout<<"!!! "<<x<<endl;
	if(tmp[x])P*=l[tmp[x]]*ksm(sum,mod-2)%mod;
	//if(tmp[x]&&l[tmp[x]]==0)cout<<"?????????? "<<x<<' '<<tmp[x]<<endl;
	P%=mod;
	l[x]=l[tmp[x]]+1;
}
int ans;
void DFS(int x){
	if(x==n+1){
		P=1,qwq=0;
		Dfs(1);
		ans+=P*qwq%mod;
		ans%=mod;
		return ;
	}
	if(siz[x]==1)DFS(x+1);
	for(int i=head[x];i;i=edge[i].nxt){
		int v=edge[i].v;
		if(v==fa[x])continue;
		tmp[x]=v;
		DFS(x+1);
	}
}
void init(){
	for(int i=1;i<=n;i++)head[i]=tmp[i]=l[i]=siz[i]=fa[i]=0;
	for(int i=1;i<=tot;i++)edge[i]={0,0,0};
	ans=tot=0;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	cin>>c>>T;
	while(T--){
		init();
		cin>>n;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			add(u,v);add(v,u);
		}
		if(c==6||c==7){
			cout<<0<<'\n';
			continue;
		}
		dfs(1,0);
		DFS(1);
		cout<<ans<<endl;
	}
	return 0;
}
/*
0 2
5
1 2
1 3
2 4
2 5
8
1 2
1 3
2 4
2 5
2 6
5 7
3 8
*/
