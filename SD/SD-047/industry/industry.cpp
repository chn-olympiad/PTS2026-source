#include<bits/stdc++.h>
using namespace std;
int c,n,m;
struct node{
	int v,nxt;
}a[200005];
int head[100005],tot;
void add(int u,int v){
	a[++tot].v=v;
	a[tot].nxt=head[u];
	head[u]=tot;
	return;
}
string ss[2005][2005];
void dfs(int x,int fa,int rt){
	set<string,greater<string>> s;
	int fl=0;
	for(int i=head[x];i;i=a[i].nxt){
		int y=a[i].v;
		if(y==fa)continue;
		dfs(y,x,rt);
		s.insert(ss[rt][y]);// 
		fl=1;
	}
	if(fl){
		string tp="1";
		for(auto x:s)tp+=x;
		tp+="1";
		ss[rt][x]=tp;
	}
	else ss[rt][x]="0";
}
int dep[100005];
int f[100005][25];
void dfs2(int x,int fa){
	dep[x]=dep[fa]+1;
	f[x][0]=fa;
	for(int i=1;i<=20;i++)f[x][i]=f[f[x][i-1]][i-1];
	for(int i=head[x];i;i=a[i].nxt){
		int y=a[i].v;
		if(y==fa)continue;
		dfs2(y,x);
	}
	return;
}
int lca(int x,int y){
	if(dep[y]>dep[x])swap(x,y);
	for(int i=20;i>=0;i--)if(dep[f[x][i]]>=dep[y])x=f[x][i];
	if(x==y)return x;
	for(int i=20;i>=0;i--){
		if(f[x][i]!=f[y][i])x=f[x][i],y=f[y][i];
	}
	return f[x][0];
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	cin>>c>>n;
	for(int i=1;i<n;i++){
		int u,v;
		cin>>u>>v;
		add(u,v);
		add(v,u);
	}
	dfs2(1,0);
	if(c>4)for(int i=1;i<=n;i++)dfs(i,0,i);
	cin>>m;
	while(m--){
		int s,t,ox,oy,r;
		cin>>s>>t>>ox>>oy>>r;
		if(r==2){
			int ans=0;
			for(int i=head[s];i;i=a[i].nxt){
				int y=a[i].v;
				if(y==t)ans=1;
			}
			cout<<ans<<"\n";
		}
		else if(r==1){
			if(ox==0||oy==0)cout<<1<<"\n";
			else cout<<dep[s]+dep[t]-2*dep[lca(s,t)]+1<<"\n";
		}
		else if(ox==0&&oy==0){
			int cnt=1;
			for(int i=1;i<=n;i++){
				if(ss[s][i]>ss[s][t])cnt++;
				if(cnt>r)break;
			}
			if(cnt<=r)cout<<1<<"\n";
			else cout<<0<<"\n";
		}
	}
	return 0;
}//TeamA$2026SX_Day2*AC~
