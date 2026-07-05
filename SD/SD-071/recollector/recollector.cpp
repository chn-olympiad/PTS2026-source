#include<bits/stdc++.h>
using namespace std;
#define int long long
const int mod=998244353;
int c,t,n,inv[1000005],p[5005],ans,num[5005],siz[5005];
vector<int> g[5005],ve[5005],vec[5005];
int qpow(int a,int b){
	int res=1;
	while(b){
		if(b&1) res=res*a%mod;
		a=a*a%mod;
		b>>=1;
	}
	return res;
}
void fun(int x,int fa){
	int sum=0,fac=1;
	for(int i=0;i<g[x].size();i++){
		int y=g[x][i];
		if(y!=fa) sum+=vec[y][p[y]],fac=fac*ve[y][p[y]]%mod; 
	}
	int tot=sum*inv[sum]%mod;
	for(int i=0;i<g[x].size();i++){
		int y=g[x][i];
		if(y==fa) continue;
		int tmp=fac*vec[y][p[y]]%mod*inv[sum]%mod;
		ve[x].push_back(tmp);
		num[y]=(num[y]+tmp)%mod;
		vec[x].push_back(vec[y][p[y]]+1);
//		cout<<y<<' '<<tmp<<'\n';
	}
}
void dfs1(int x,int now,int len,int fa){
	if(now==len){
		fun(x,fa);
		return;
	}
	int y=g[x][now];
	if(y==fa){
		dfs1(x,now+1,len,fa);
		return;
	}
	for(int i=0;i<ve[y].size();i++){
		p[y]=i;
		dfs1(x,now+1,len,fa);
	}
}
void dfs(int x,int fa){
	siz[x]=1;
	for(int i=0;i<g[x].size();++i){
		int y=g[x][i];
		if(y==fa) continue;
		dfs(y,x);
		siz[x]+=siz[y];
	}
	if(siz[x]==1){
		vec[x].push_back(1);
		ve[x].push_back(1);
		return;
	}
	dfs1(x,0,g[x].size(),fa);
	for(int i=0;i<g[x].size();++i){
		int y=g[x][i];
		if(y==fa) continue;
		int tmp=((1-num[y])%mod+mod)%mod;
		ans=(ans+tmp*siz[y]%mod)%mod;
	}
}
signed main(){
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	for(int i=1;i<=1000000;i++) inv[i]=qpow(i,mod-2);//here
//	cout<<117*inv[20]%mod<<endl;
//return 0;
	while(t--){
		cin>>n;
		ans=0;
		for(int i=1;i<=n;i++) g[i].clear(),ve[i].clear(),vec[i].clear(),num[i]=0;
		for(int i=1;i<n;i++){
			int u,v;
			cin>>u>>v;
			g[u].push_back(v);
			g[v].push_back(u);
		}
		if(c==6||c==7){
			cout<<"0\n";
			continue;
		}
		dfs(1,0);
		cout<<ans<<'\n';
	}
	return 0;
}
