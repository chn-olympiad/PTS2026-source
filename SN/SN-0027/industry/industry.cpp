#include<bits/stdc++.h>
using namespace std;
const int maxn=1e5+10;
int n,id,T,m,ans;
struct edge{
	int to,nxt;
}e[2*maxn];
int head[maxn],edgenum,in[maxn];
void add_edge(int u,int v){
	e[++edgenum].nxt=head[u];
	e[edgenum].to=v;
	head[u]=edgenum;
} 
vector<int> x,y;
map<int,int> mp[maxn];

int f[1005][1005];
vector<int> s[maxn];
void dfs(int u,int fa){
	for(int i=head[u];i;i=e[i].nxt){
		int v=e[i].to;
		if(v==fa) continue;
		dfs(v,u);
		s[u].push_back(v);
		for(auto x:s[v]) s[u].push_back(x);
	}
}
bool cmp(int x,int y){
	for(int i=0;i<min(s[x].size(),s[y].size());i++){
		if(s[x][i]>s[y][i]) return 1;
		if(s[x][i]<s[y][i]) return 0;
	}
	return s[x].size()>s[y].size();
}
int b[maxn];
void calc(int x){
	for(int i=1;i<=n;i++) s[i].clear();
	dfs(x,0);
	for(int i=1;i<=n;i++){
		sort(s[i].begin(),s[i].end());
		reverse(s[i].begin(),s[i].end());
	}
	for(int i=1;i<=n;i++){
		f[x][i]=1;
		for(int j=1;j<=n;j++){
			f[x][i]+=cmp(j,i);
		}
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>id;
	cin>>n;
	for(int i=1,u,v;i<n;i++){
		cin>>u>>v;
		add_edge(u,v),add_edge(v,u);
		in[u]++,in[v]++;
	}
	int mid=0;
	if(id==1){
		for(int i=1;i<=n;i++){
			if(in[i]==n-1){
				mid=i;break;
			}
		}
		for(int i=1;i<=n;i++) mp[i][i]=1;
		for(int i=1;i<=n;i++){
			if(mid!=i){
				mp[mid][i]=2;
				mp[i][mid]=2;
			}
		}
	}
	cin>>m;
	if(id==1){
		for(int i=1,s,t,opx,opy,r;i<=m;i++){
			ans=0;
			cin>>s>>t>>opx>>opy>>r;
			x.clear(),y.clear();
			if(id==1){
				if(opx==0) x.push_back(s);
				else x.push_back(s),x.push_back(mid),x.push_back(t);
				if(opy==0) y.push_back(t);
				else y.push_back(s),y.push_back(mid),y.push_back(t);
				for(auto u:x){
					for(auto v:y){
						if(mp[u][v]==0) mp[u][v]=3;
						ans+=(mp[u][v]<=r);
					}
				}
				cout<<ans<<'\n';
			}
		}
	}
	
	if(n<=10 && m<=10){
		for(int i=1;i<=n;i++){
			calc(i);
		}
		while(m--){
			int s,t,opx,opy,r;
			cin>>s>>t>>opx>>opy>>r;
			cout<<(f[s][t]<=r)<<'\n';
		}
	}
}

