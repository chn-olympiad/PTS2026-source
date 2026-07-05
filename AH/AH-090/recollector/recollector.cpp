#include<bits/stdc++.h>
using namespace std;
const int mod=998244353;
int c,t;
int n;
int a[5005];
vector<int>ve[5005];
int z[5005][5005];
int f[5005];
int xu[5005],len=0;
int fa[5005];
int lo[5005];
bool s[5005];
int u,v;
int sum=0;
long long ans=0;
long long fastpow(int x,int y){
	if(y==0)return 1;
	long long t=fastpow(x,y>>1);
	t=t*t%mod;
	if(y&1)return t*x%mod;
	return t;
}
void js(int x,int fa,int lo){
	sum=sum+lo;
	for(int i=0;i<ve[x].size();i++){
		if(ve[x][i]!=fa){
			if(z[x][ve[x][i]]){
				js(ve[x][i],x,lo);
			}
			else{
				js(ve[x][i],x,lo+1);
			}
		}
	}
}
void getxu(int x,int fa){
	for(int i=0;i<ve[x].size();i++){
		if(ve[x][i]!=fa)getxu(ve[x][i],x);
	}
	f[x]=fa;
	xu[++len]=x;
}
void dfs(int xx,long long gai){
	if(xx==n+1){
		sum=0;
		js(1,0,0);
		ans=(ans+sum*gai%mod)%mod;
		return;
	}
	int x=xu[xx];
	if(ve[x].size()==1&&x!=1){
		lo[x]=1;
		dfs(xx+1,gai);
		return;
	}
	int sum=0;
	for(int i=0;i<ve[x].size();i++){
		if(ve[x][i]!=f[x]){
			sum=sum+lo[ve[x][i]];
		}
	}
	for(int i=0;i<ve[x].size();i++){
		if(ve[x][i]!=f[x]){
			z[x][ve[x][i]]=1;
			lo[x]=lo[ve[x][i]]+1;
			dfs(xx+1,gai*lo[ve[x][i]]%mod*fastpow(sum,mod-2)%mod);
			z[x][ve[x][i]]=0;
		}
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<n;i++){
			cin>>u>>v;
			ve[u].push_back(v);
			ve[v].push_back(u);
		}
		ans=0;
		len=0;
		getxu(1,0);
		dfs(1,1);
		cout<<ans<<endl;
		for(int i=1;i<=n;i++){
			while(ve[i].size())ve[i].pop_back();
		}
	}
	return 0;
}
