#include<iostream>
#include<vector>
using namespace std;
const int N=5005,mod=998244353;
int c,T,n,x,y,ans,f[N],fa[N],son[N];
vector<int> t[N];
int ksm(int x,int p){
	int ans=1,POW=x;
	while(p){
		if(p&1)ans=ans*1ll*POW%mod;
		POW=POW*1ll*POW%mod;p>>=1;
	}
	return ans;
}
void dfs(int x,int fat){
	fa[x]=fat;
	for(int i=0;i<t[x].size();i++){
		int y=t[x][i];
		if(y!=fat)dfs(y,x);
	}
}
int calc(int x){
	f[x]=1;int gl=1,sum=0;
	for(int i=0;i<t[x].size();i++){
		int y=t[x][i];
		if(y!=fa[x]){
			gl=gl*1ll*calc(y)%mod;
			sum+=f[y];
		}
	}
	for(int i=0;i<t[x].size();i++){
		int y=t[x][i];
		if(y!=fa[x]&&y==son[x]){
			gl=gl*1ll*f[y]%mod*ksm(sum,mod-2)%mod;
			f[x]=f[y]+1;
			break;
		}
	}
	return gl;
}
int sum(int x,int s){
	int S=s;
	for(int i=0;i<t[x].size();i++){
		int y=t[x][i];
		if(y!=fa[x])S+=sum(y,s+(y!=son[x]));
	}
	return S;
}
void dfs1(int x){
	if(x>n){
		ans=(ans+calc(1)*1ll*sum(1,0)%mod)%mod;
		return ;
	}
	bool child=0;
	for(int i=0;i<t[x].size();i++){
		int y=t[x][i];
		if(y!=fa[x]){
			son[x]=y;child=1;
			dfs1(x+1);
		}
	}
	if(!child)dfs1(x+1);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>T;
	while(T--){
		cin>>n;ans=0;
		for(int i=1;i<=n;i++)t[i].clear();
		for(int i=1;i<n;i++){
			cin>>x>>y;
			t[x].push_back(y);
			t[y].push_back(x);
		}
		dfs(1,0);dfs1(1);
		cout<<ans<<"\n";
	}
	return 0;
}
