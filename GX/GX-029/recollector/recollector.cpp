#include<bits/stdc++.h>
using namespace std;
const long long p=998244353,N=5001;
long long gcd(long long a,long long b){
	if(b==0)return a;
	return gcd(b,a%b);
}
long long ksm(long long a,long long b){
	if(a==1||b==0)return 1;
	if(b==1)return a%p;
	long long t=ksm(a,b/2)%p;
	if(b%2==0)return t*t%p;
	return t*t%p*a%p;
}
long long musll(long long a,long long b){
	return (a*ksm(b,p-2))%p;
}
pair<long long,long long> add(pair<long long,long long>a,pair<long long,long long> b){
	if(a.first==0||a.second==0)return b;
	if(b.first==0||b.second==0)return a;
	pair<long long,long long> c;
	long long t=gcd(a.second,b.second);
	c.second=a.second/t*b.second;
	c.first=(a.first*(c.second/a.second))+(b.first*(c.second/b.second));
	return c;
}
int c,t;
vector<int>g[N];
int n,dep[N],dis[N],son[N];
pair<long long,long long>reco[N];
void dfs1(int x,int fa){
	dep[x]=dep[fa]+1;
	dis[x]=dep[x];
	for(int i=0;i<int(g[x].size());i++){
		int y=g[x][i];
		if(y==fa)continue;
		dfs1(y,x);
		dis[x]=max(dis[x],dis[y]);
	}son[fa]+=dis[x]-dep[x]+1;
}
void dfs2(int x,int fa){
	reco[x].first=son[fa]-(dis[x]-dep[x]+1);
	reco[x].second=son[fa];
	reco[x]=add(reco[x],reco[fa]);
	for(int i=0;i<int(g[x].size());i++){
		int y=g[x][i];
		if(y==fa)continue;
		dfs2(y,x);
	}
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n;
		for(int i=1;i<=n-1;i++){
			int x,y;
			cin>>x>>y;
			g[x].push_back(y);
			g[y].push_back(x);
		}
		dfs1(1,0);
		dfs2(1,0);
		pair<long long,long long> ans;
		ans.first=0;
		ans.second=0;
		for(int i=1;i<=n;i++){
			ans=add(ans,reco[i]);
			g[i].clear();
			son[i]=dep[i]=dis[i]=reco[i].first=reco[i].second=0;
		}
		son[0]=0;
		cout<<musll(ans.first,ans.second)<<endl;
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
