#include<bits/stdc++.h>
using namespace std;
const int N=20,M=2e5+10;
int n,m,cid;
int rt,f[N][N];
vector<int>g[M],son[N];
int fa[N],ok[N][N];
void dfs(int x,int pa){
	fa[x]=pa;
	for(int y:g[x]){
		if(y==pa)continue;
		dfs(y,x);
		son[x].push_back(y);
		for(int z:son[y])son[x].push_back(z);
	}return ;
}
int cmp(int x,int y){
	if(ok[x][y]!=-2)return ok[x][y];
	int ans=-1;
	for(int i=0;i<min((int)son[x].size(),(int)son[y].size());i++){
		int w=cmp(son[x][i],son[y][i]);
		if(w==-1)continue;
		ans=w;break;
	}
	if(ans==-1){
		if(son[x].size()>son[y].size())ans=1;
		if(son[x].size()<son[y].size())ans=0;
	}
	ok[x][y]=ans;
	return ans;
}
bool smp(int x,int y){return (cmp(x,y)==1);}
void dfs2(int x,int pa){
	for(int y:g[x]){
		if(y==pa)continue;
		dfs2(y,x);
	}
	sort(son[x].begin(),son[x].end(),smp);
}
int tot=0;
int check(int s,int t,int r){
	int ans=0;
	if(s==rt){
		if(t==rt)ans+=(1<=r);
		else ans+=(2<=r);
	}
	else{
		if(t==s)ans+=(1<=r);
		else if(t==rt)ans+=(2<=r);
		else ans+=(3<=r);
	}return ans;
}
void work(){
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		int ans=0;
		if((!ox&&!oy)||s==t)ans+=check(s,t,r);
		else if(ox&&!oy){
			if(s!=rt)ans+=check(s,t,r);
			if(t!=rt)ans+=check(t,t,r);
			ans+=check(rt,t,r);
		}
		else if(!ox&&oy){
			if(s!=rt)ans+=check(s,s,r);
			if(t!=rt)ans+=check(s,t,r);
			ans+=check(s,rt,r);
		}
		else{
			if(s!=rt){
				ans+=check(s,s,r);
				ans+=check(s,rt,r);
				if(t!=rt)ans+=check(s,t,r);
			}
			if(t!=rt){
				if(s!=rt)ans+=check(t,s,r);
				ans+=check(t,rt,r);
				ans+=check(t,t,r);
			}
			if(s!=rt)ans+=check(rt,s,r);
			if(t!=rt)ans+=check(rt,t,r);
			ans+=check(rt,rt,r);
		}
		cout<<ans<<"\n";
	}
	return ;
}
signed main(){
	ios::sync_with_stdio(false);
	cin.tie(0);
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>cid;
	cin>>n;
	for(int i=1;i<n;i++){
		int x,y;cin>>x>>y;
		g[x].push_back(y);
		g[y].push_back(x);
	}
	for(int i=1;i<=n;i++)
	if(g[i].size()>1)rt=i,++tot;
	if(tot==1){
		work();
		return 0;
	}
	for(int i=1;i<=n;i++){
		for(int j=1;j<=n;j++)son[j].clear();
		rt=i;dfs(rt,0);
		for(int j=1;j<=n;j++)
		for(int k=1;k<=n;k++)ok[j][k]=-2;
		dfs2(rt,0);
		for(int j=1;j<=n;j++){
			int cnt=0;
			for(int k=1;k<=n;k++)
			if(cmp(k,j)==1)++cnt;
			++cnt;
			f[i][j]=cnt;
		}
	}
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(!ox&&!oy){
			if(f[s][t]<=r)cout<<1<<"\n";
			else cout<<0<<"\n";
		}
	}
	return 0;
}
/*
0
10
8 9
4 5
2 9
10 3
7 6
4 9
4 3
1 6
10 7
10
9 6 0 0 8
7 2 0 0 10
4 3 0 0 10
9 10 0 0 1
8 10 0 0 3
10 1 0 0 10
8 6 0 0 3
7 5 0 0 6
10 9 0 0 10
4 9 0 0 2

*/
