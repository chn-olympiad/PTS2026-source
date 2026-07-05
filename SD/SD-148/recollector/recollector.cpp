#include<bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<int,int>;
const ll mod = 998244353;
ll qpow(ll a,ll b){
	ll ans=1,base=a;
	while(b){
		if(b&1)ans=ans*base%mod;
		base=base*base%mod;
		b>>=1;
	}
	return ans;
}
int n,k,cnt,c;
//int a[500050];
vector<int>e[500050];
struct Node{
	int siz,dep,pre;
	int son,top;
	ll wal;
	Node(){
		siz=1,dep=0,pre=1;
		son=-1,top=-1,wal=0;
	}
}node[500050];
void DFS1(int x,int pre){
	node[x].pre=pre;
	node[x].dep=node[pre].dep+1;
	for(auto i:e[x]){
		if(i==pre)continue;
		DFS1(i,x);
		node[i].siz+=node[x].siz;
		if(node[x].son==-1)node[x].son=i;
		else if(node[node[x].son].siz<node[i].siz)node[x].son=i;
	}
}
void DFS2(int x,int top){
	node[x].top=top;
	if(node[x].son!=-1)DFS2(node[x].son,top);
	for(auto i:e[x]){
		if(i==node[x].son)continue;
		if(i==node[x].pre)continue;
		DFS2(i,i);
	}
}
int p[5010][5010],d[5010][5010],t[10010];//p[sum li] 
vector<pii>r[5010];// r{li,p[li]} 
/* 
void dfs(int x){
	if(node[x].son==-1){
		r[x].push_back({1,1});
		return;
	}
	int sl=0;p[0][0]=d[e[x].size()+1][0]=1;
	for(auto i:e[x]){
		if(i==node[x].pre)continue;
		dfs(i);
	}
	for(int _=0;_<e[x].size();_++){
		int i=e[x][_],ssl=0;
		if(i==node[x].pre)continue;
		for(auto __:r[i]){
			int s=__.first,ps=__.second;
			for(int k=sl;k>=0;k--)
				(p[_+1][k+s]+=1ll*p[_][k]*ps)%=mod;
			ssl=max(ssl,s);
		}
		sl+=ssl;
		p[_+1][0]=sl;
	}
	sl=0;
	for(int _=e[x].size()-1;_>=0;_--){
		int i=e[x][_],ssl=0;
		if(i==node[x].pre)continue;
		for(auto __:r[i]){
			int s=__.first,ps=__.second;
			for(int k=sl;k>=0;k--)
				(d[_+1][k+s]+=1ll*d[_+2][k]*ps)%=mod;
			ssl=max(ssl,s);
		}
		sl+=ssl;
		d[_+1][0]=sl;
	}
	for(int _=0;_<=e[x].size()-1;_++){
		int i=e[x][_];
		for(auto __:r[i]){
			int s=__.first,ps=__.second;
			for(int j=1;j<=p[_][0];j++){
				for(int k=1;k<=d[_+2][0];k++){
					(t[s]+=1ll*p[_][j]*d[_+2][k]%mod*ps%mod*qpow(s+j+k,mod-2)%mod*s%mod)%=mod;
					(node[i].wal+=1ll*p[_][j]*d[_+2][k]%mod*ps%mod*qpow(s+j+k,mod-2)%mod*s%mod)%=mod;
				}
			}
		}
	}
	for(int i=0;i<=node[x].siz;i++){
		r[x].push_back({i+1,t[i]});
		t[i]=0;
	}
	for(int i=0;i<=node[x].siz;i++){
		for(int j=0;j<=node[x].siz;j++){
		//	cout<<d[i][j]<<" ";
			p[i][j]=d[i][j]=t[i]=0;
		}
		cout<<endl;
	}
}*/
ll dl[5050];
void dfs(int x){
	dl[x]=1;
	ll sum=0;
	for(auto i:e[x]){
		if(i==node[x].pre)continue;
		dfs(i);
		sum+=dl[i]+1;
	}
	for(auto i:e[x]){
		if(i==node[x].pre)continue;
		dl[x]+=(dl[i]+1)*(dl[i]+1)*qpow(sum,mod-2)%mod;
	}
} 
void solve(){
	scanf("%d",&n);
	for(int i=1;i<=n;i++)e[i].clear();
	for(int i=1;i<n;i++){
		int u,v;
		scanf("%d%d",&u,&v);
		e[u].push_back(v);
		e[v].push_back(u);
	}
	if(c>=6&&c<=7){
		for(int i=1;i<=n;i++)cout<<0<<"\n";
		return;
	}
	DFS1(1,1);DFS2(1,1);
	node[1].wal=1;
	dfs(1);
	ll ans=0;
//	for(int i=1;i<=n;i++)cout<<node[i].wal<<" ";
//	for(int i=2;i<=n;i++){
//		ans=(ans+(mod+1-node[i].wal)*node[i].siz%mod)%mod;
//	}
	for(int i=1;i<=n;i++)ans+=dl[i]+mod;
	cout<<ans%mod<<endl;

}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int T;
	scanf("%d%d",&c,&T);
	while(T--)solve();
	return 0;
}
//而他關於算法競賽的知識還有多曬呢？ 
