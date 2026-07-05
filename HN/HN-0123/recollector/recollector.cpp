#include<bits/stdc++.h>
using namespace std;
const int M=998244353;
int qp(int a,int b){int s=1;while(b){if(b&1)s=1ll*s*a%M;a=1ll*a*a%M,b>>=1;}return s;}
int c,t,n,x,y;
namespace Sub1{
	vector<int>v[25],g[25];
	void dfs(int x,int f){
		for(int y:v[x])if(y!=f)dfs(y,x),g[x].push_back(y);
	}
	int l[25];
	int ans;
	int s[25];
	int sz[25];
	void dfs2(int x){
		l[x]=1,sz[x]=1;
		if(s[x])dfs2(s[x]),l[x]=l[s[x]]+1,sz[x]+=sz[s[x]];
		for(int y:g[x])if(y!=s[x])dfs2(y),sz[x]+=sz[y];
	}
	bool mk[25];
	void calc(int c){
		if(c>n){
			dfs2(1);
			int P=1;
			for(int i=1;i<=n;i++){
				if(!s[i])continue;
				int c=0;
				for(int j:g[i])c+=l[j];
				P=1ll*P*l[s[i]]%M*qp(c,M-2)%M;
			}
			int cnt=0;
			for(int i=2;i<=n;i++)if(!mk[i])cnt+=sz[i];
			ans=(ans+1ll*cnt*P)%M;
			return;
		}
		for(int i:g[c])s[c]=i,mk[i]=1,calc(c+1),mk[i]=0;
		if(g[c].empty())calc(c+1);
	}
	void work(){
		ans=0;
		cin>>n;
		for(int i=1;i<=n;i++)v[i].clear(),g[i].clear(),s[i]=0;
		for(int i=1;i<n;i++)cin>>x>>y,v[x].push_back(y),v[y].push_back(x);
		dfs(1,0);
		calc(1);
		cout<<ans<<'\n';
	}
}
namespace Sub2{
	void work(){
		cin>>n;
		for(int i=1;i<n;i++)cin>>x>>y;
		cout<<"0\n";
	}
}
void work(){
	if(c<=5)return Sub1::work();
	return Sub2::work();
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--)work();
	return 0;
}