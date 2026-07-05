#include<bits/stdc++.h>
using namespace std;
vector<int> bs[100005];
int du[100005];
int s,t,x,y,r;
bool check1(int a,int b,int mid){
	if(a==b)return 1;
	else if(a==mid){
		if(r>=2)return 1;
		else return 0;
	}
	else if(b==mid){
		if(r>=2)return 1;
		else return 0;
	}
	else{
		if(r>=3)return 1;
		else return 0;
	}
}
void solve1(){
	int n;
	cin>>n;
	int mid=0;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		bs[u].push_back(v);
		bs[v].push_back(u);
		du[u]++;
		du[v]++;
		if(du[u]!=1)mid=u;
		if(du[v]!=1)mid=v;
	}
	int m;
	cin>>m;
	while(m--){
		cin>>s>>t>>x>>y>>r;
		int ans=0;
		if(x==0 && y==0)ans+=check1(s,t,mid);
		if(x==1 && y==0){
			if(s==t)ans+=check1(s,t,mid);
			else if(s==mid || t==mid)ans+=check1(s,t,mid),ans+=check1(t,t,mid);
			else ans+=check1(s,t,mid),ans+=check1(mid,t,mid),ans+=check1(t,t,mid);
		}
		if(x==0 && y==1){
			if(s==t)ans+=check1(s,t,mid);
			else if(s==mid || t==mid)ans+=check1(s,s,mid),ans+=check1(s,t,mid);
			else ans+=check1(s,s,mid),ans+=check1(s,mid,mid),ans+=check1(s,t,mid);
		}
		if(x==1 && y==1){
			if(s==t)ans+=check1(s,t,mid);
			else if(s==mid || t==mid)ans+=check1(s,s,mid),ans+=check1(s,t,mid),ans+=check1(t,s,mid),ans+=check1(t,t,mid);
			else ans+=check1(s,s,mid),ans+=check1(s,t,mid),ans+=check1(t,s,mid),ans+=check1(t,t,mid),ans+=check1(s,mid,mid),ans+=check1(t,mid,mid),ans+=check1(mid,t,mid),ans+=check1(mid,s,mid),ans+=check1(mid,mid,mid);
			
		}
		cout<<ans<<'\n';
	}
	return;
}
int f[100005][21];
int dep[100005];
void dfs2(int x,int fa){
	dep[x]=dep[fa]+1;
	f[x][0]=fa;
	for(int i=1;i<=20;i++)f[x][i]=f[f[x][i-1]][i-1];
	for(int v:bs[x])if(v!=fa)dfs2(v,x);
	return;
}
int lca(int x,int y){
	int ret=0;
	if(dep[x]>dep[y])swap(x,y);
	for(int i=20;i>=0;i--)if(dep[f[y][i]]>dep[x])y=f[y][i],ret+=(1<<i);
	if(dep[y]>dep[x])ret++,y=f[y][0];
	if(x==y)return ret;
	for(int i=20;i>=0;i--)if(f[y][i]!=f[x][i])y=f[y][i],x=f[x][i],ret+=(1<<(i+1));
	if(x!=y)ret+=2;
	return ret;
}
void solve2(){
	int n;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		bs[u].push_back(v);
		bs[v].push_back(u);
		du[u]++;
		du[v]++;
	}
	dfs2(1,0);
	int m;
	cin>>m;
	while(m--){
		cin>>s>>t>>x>>y>>r;
		int ans=0;
		if(x==0 || y==0)ans=1;
		else ans=lca(s,t)+1;
		cout<<ans<<'\n';
	}
	return;
}
int pm[2005][2005];
struct se{
	vector<se> own_set;
	int pos;
}my_set[2005];
bool operator< (se x,se y){
	if(x.own_set.empty())return 0;
	if(y.own_set.empty())return 1;
	//sort(x.own_set.begin(),x.own_set.end());
	//sort(y.own_set.begin(),y.own_set.end());
	for(int i=0;i<min(x.own_set.size(),y.own_set.size());i++){
		if(x.own_set[i]<y.own_set[i])return 1;
		if(y.own_set[i]<x.own_set[i])return 0;
	}
	return y.own_set.size()<x.own_set.size();
} 
bool operator== (se x,se y){
	return !(x<y || y<x);
} 
void dfs(int x,int fa){
	for(int v:bs[x])if(v!=fa){
		dfs(v,x);
		my_set[x].own_set.push_back(my_set[v]);
		for(se i:my_set[v].own_set)my_set[x].own_set.push_back(i);
	}
	sort(my_set[x].begin(),my_set[x].end());
	return;
}
void solve(){
	int n;
	cin>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		bs[u].push_back(v);
		bs[v].push_back(u);
		du[u]++;
		du[v]++;
	}
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++)my_set[j].own_set.clear(),my_set[j].pos=j;
		dfs(i,0);
		sort(my_set+1,my_set+1+n);
		int pos=1;
		pm[i][my_set[1].pos]=1;
		for(int j=2;j<=n;j++){
			if(!(my_set[j]==my_set[j-1]))pos=j;
			pm[i][my_set[j].pos]=pos;
		}
	}
	int m;
	cin>>m;
	while(m--){
		cin>>s>>t>>x>>y>>r;
		int ans=0;
		if(x==0 && y==0){
			if(pm[s][t]<=r)ans++;
		}
		cout<<ans<<'\n';
	}
	return;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c;
	cin>>c;
	if(c==1)solve1();
	else if(c==2)solve2();
	else solve();
	return 0;
}
