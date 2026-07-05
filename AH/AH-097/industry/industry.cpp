#include <bits/stdc++.h>
using namespace std;
int c,n,m,s,t,x,y,r,a,b,vis[100005];
struct date{
	int a,i,r;
}dis[100005];
bool cmp(date a,date b){
	return a.a>b.a;
}
vector<int>v[100005];
int dfs(int s){
	int sum=0;
	int len=v[s].size(),f=1;
	for(int i=0;i<len;i++){
		if(!vis[v[s][i]]){
			vis[v[s][i]]=1;
			sum+=dfs(v[s][i]);
			f=0;
		}
	}
	if(f) return 1;
	dis[s].a+=sum;
	return dis[s].a;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		cin>>a>>b;
		v[a].push_back(b);
		v[b].push_back(a);
	} 
	cin>>m;
	dis[0].r=1;
	while(m--){
		cin>>s>>t>>x>>y>>r;
		memset(vis,0,sizeof(vis));
		for(int i=1;i<=n;i++) dis[i].i=i,dis[i].a=1,dis[i].r=0;
		vis[s]=1;
		dfs(s);
		sort(dis+1,dis+n+1,cmp);
		for(int i=1;i<=n;i++){
			if(dis[i].a==dis[i-1].a) dis[i].r=dis[i-1].r;
			else dis[i].r=i;
			if(dis[i].i==t){
				if(dis[i].r<=r) cout<<1<<'\n';
				else cout<<0<<'\n';
				break;
			}
		}
	}
	return 0;
}
