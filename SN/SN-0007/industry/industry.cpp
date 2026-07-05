#include<bits/stdc++.h>
using namespace std;
const int N=1e5+10;
int n,m;
int head[N],tot,d[N];
struct node{
	int next,to;
}edge[N<<1];
void read(int from,int to){
	edge[++tot]={head[from],to};
	head[from]=tot;
}
int siz[N];
int p;
vector<int>g[N];
void dfs(int x,int fa){
	siz[x]=1;
	for(int i=head[x];i;i=edge[i].next){
		int y=edge[i].to;
		if(y==fa)continue;
		dfs(y,x);
		siz[x]+=siz[y];
		for(int k:g[y])g[x].push_back(k);
		g[x].push_back(siz[y]);
	}
}
bool cmp(int x,int y){
	return x>y;
}
int cal(int x,int y,int k){
	int ret=0;
	if(x!=p&&y!=p){
		if(x!=y)ret=3;
		else ret=1;
	}
	else if(x==p&&y==p){
		ret=1;
	}
	else if(x==p&&y!=p){
		ret=2;
	}
	else if(x!=p&&y==p){
		ret=2;
	}
	if(ret<=k)return 1;
	return 0;
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int c;
	cin>>c;
	if(c==1){
		cin>>n;
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			d[x]++,d[y]++;
		}
		p=0;
		for(int i=1;i<=n;i++){
			if(d[i]==n-1)p=i;
		}
		cin>>m;
		for(int i=1;i<=m;i++){
			int s,t,ox,oy,r,ans=0;
			cin>>s>>t>>ox>>oy>>r;
			ans+=cal(s,t,r);
			if(ox){
				ans+=cal(t,t,r);
				if(s!=p&&t!=p)ans+=cal(p,t,r);
			}
			if(oy){
				ans+=cal(s,s,r);
				if(s!=p&&t!=p)ans+=cal(s,p,r);
			}
			if(ox&&oy){
				ans+=cal(t,s,r);
				if(s!=p&&t!=p){
					ans+=cal(p,s,r);
					ans+=cal(t,p,r);
					ans+=cal(p,p,r);
				}
			}
			cout<<ans<<"\n";
		}
	}
	if(c>1){
		cin>>n;
		for(int i=1;i<n;i++){
			int x,y;
			cin>>x>>y;
			read(x,y),read(y,x);
		}
		cin>>m;
		for(int z=1;z<=m;z++){
			int s,t,ox,oy,r;
			cin>>s>>t>>ox>>oy>>r;
			for(int i=1;i<=n;i++)g[i].clear();
			dfs(s,0);
			for(int i=1;i<=n;i++){
				sort(g[i].begin(),g[i].end(),cmp);
			}
			int num=1;
			for(int i=1;i<=n;i++){
				if(i!=t){
					int fl=0;
					for(int j=0;j<min(g[i].size(),g[t].size());j++){
						if(g[i][j]>g[t][j]){
							fl=1;
							break;
						}
						if(g[i][j]<g[t][j]){
							fl=2;
							break;
						}
					}
					if(!fl){
						if(g[i].size()>g[t].size())fl=1;
					}
					if(fl)num++;
					if(num>r)break;
				}
			}
			if(num<=r)cout<<"1\n";
			else cout<<"0\n";	
		}
	}
	return 0;
}
