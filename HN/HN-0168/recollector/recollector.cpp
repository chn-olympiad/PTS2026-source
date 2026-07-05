#include<bits/stdc++.h>
#define int long long
using namespace std;
const int N=55,mod=998244353;
void rd(int &x){
	x=0;char c=getchar();
	while(c>'9'||c<'0')c=getchar();
	while(c<='9'&&c>='0')x=x*10+c-'0',c=getchar();
}
int power(int x,int y){
	int s=1;
	while(y){
		if(y&1)s=s*x%mod;
		x=x*x%mod,y>>=1;
	}
	return s;
}
int n,ans;
vector<int>a[N];
vector<int>p[N];
vector<int>l[N];
int siz[N];
void get(int now,int x,int ffa){
	if(now>=a[x].size())return ;
	if(a[now]==ffa)get(now+1,x,ffa);
	
}
void dfs(int x,int ffa){ 
	siz[x]=1;
	if(a[x].size()==1)
		return p[x].push_back(1),l[x].push_back(1),void();
	for(auto y:a[x]){
		if(y==ffa)continue;
		dfs(y,x);
		siz[x]+=siz[y];
	}
	get(0,x,ffa);
	return ;
}
signed main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;cin>>u>>v;
		a[u].push_back(v);
		a[v].push_back(u);
	}
	int sum=0;
	for(int i=1;i<=n;i++)
		if(a[i].size()==1)sum++;
	if(sum==1)return cout<<"0",0;
	dfs(1,0);
	cout<<ans;
	return 0;
}