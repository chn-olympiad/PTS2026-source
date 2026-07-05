#include<bits/stdc++.h>
using namespace std;
const int N=1e5;
int c,n,m;
int rt,d[N+5]; 
int rk[20][20];
int dep[N+5],f[N+5][22];
vector<int> e[N+5],E[N+5];
void dfs(int now,int father){
	dep[now]=dep[father]+1;
	f[now][0]=father;
	for(int i=1;i<=20;++i)
		f[now][i]=f[f[now][i-1]][i-1];
	for(int son:e[now]){
		if(son==father)
			continue;
		dfs(son,now);
	}
}
int get(int x,int y){
	if(dep[x]<dep[y])	
		swap(x,y);
	for(int i=20;i>=0;--i)
		if(dep[f[x][i]]>=dep[y])
			x=f[x][i];
	if(x==y)
		return x;
	for(int i=20;i>=0;--i)
		if(f[x][i]!=f[y][i])
			x=f[x][i],y=f[y][i];
	return f[x][0];
}
int getk(int x,int y){
	if(x==y)
		return 1;
	if(x==rt)
		return 2;
	if(y==rt)
		return 2;
	return 3;
}
void dfs2(int now,int father){
	for(int son:e[now]){
		if(son==father)
			continue;
		E[now].emplace_back(son);
		dfs2(son,now);
	}
}
bool cmp(int x,int y){
	if(E[x].empty())
		return E[y].empty()^1;
	if(E[y].empty())
		return 0;
	vector<int> v1,v2;
	for(int i:E[x])
		v1.emplace_back(i);
	for(int i:E[y])
		v2.emplace_back(i);
	for(int i=0;i<v1.size();++i)
		for(int j=i+1;j<v1.size();++j)
			if(cmp(v1[i],v1[j]))
				swap(v1[i],v1[j]);
	for(int i=0;i<v2.size();++i)
		for(int j=i+1;j<v2.size();++j)
			if(cmp(v2[i],v2[j]))
				swap(v2[i],v2[j]);
	for(int i=0;i<min(v1.size(),v2.size());++i){
		if(cmp(v1[i],v2[i]))
			return true;
		if(cmp(v2[i],v1[i]))
			return false;
	}
	return v1.size()<v2.size();
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(false);
	cin.tie(0);cout.tie(0);
	cin>>c>>n;
	if(n<=10){
		for(int i=1;i<=n-1;++i){
			int u,v;
			cin>>u>>v;
			e[u].emplace_back(v);
			e[v].emplace_back(u);
		}
		for(int i=1;i<=n;++i){
			for(int i=1;i<=n;++i)
				E[i].clear();
			dfs2(i,0);
			for(int j=1;j<=n;++j)
				for(int k=1;k<=n;++k){
					if(j==k)
						continue;
					if(cmp(j,k))
						++rk[i][j];
				}
		}
		cin>>m;
		while(m--){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			cout<<(rk[s][t]+1<=r)<<'\n';
		}
		return 0;
	}
	for(int i=1;i<=n-1;++i){
		int u,v;
		cin>>u>>v;
		e[u].emplace_back(v);
		e[v].emplace_back(u);
		++d[u],++d[v];
	}
	for(int i=1;i<=n;++i)
		if(d[i]==n-1)
			rt=i;
	dfs(1,0);
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(r==1){
			int ans;
			if(ox==0&&oy==0)
				ans=(s==t);
			else if(ox==0&&oy==1)
				ans=1;
			else if(ox==1&&oy==0)
				ans=1;
			else ans=dep[s]+dep[t]-2*dep[get(s,t)]+1;
			cout<<ans<<'\n';
		}
		else{
			vector<int> v1,v2;
			v1.clear(),v2.clear();
			v1.emplace_back(s);
			if(ox==1&&s!=t){
				v1.emplace_back(t);
				if(s!=rt&&t!=rt)
					v1.emplace_back(rt);
			}
			v2.emplace_back(t);
			if(oy==1&&s!=t){
				v2.emplace_back(s);
				if(s!=rt&&t!=rt)
					v2.emplace_back(rt);
			}
			int ans=0;
			for(int i:v1)
				for(int j:v2)
					ans+=(getk(i,j)<=r);
			cout<<ans<<'\n';
		}
	}
	return 0;
}
