#include<bits/stdc++.h>
using namespace std;
const int N=4e5;
inline int read(){
	int x=0;
	int f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-')f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=(x<<3)+(x<<1)+(ch-'0');
		ch=getchar();
	}
	return x*f;
}
int c;
int n;
vector<int>g[N];
int sz[N];
int son[N];
int dep[N];
int Top[N];
int f[N];
void dfs(int u,int fa){
	f[u]=fa;
	dep[u]=dep[fa]+1;
	sz[u]=1;
	for(int i=0;i<g[u].size();i++){
		int v=g[u][i];
		if(v==fa)continue;
		dfs(v,u);
		sz[u]+=sz[v];
		if(sz[v]>sz[son[u]])son[u]=v;
	}
	return;
}
void dfs2(int u,int ttop){
	Top[u]=ttop;
	if(!son[u])return;
	dfs2(son[u],ttop);
	for(int i=0;i<g[u].size();i++){
		int v=g[u][i];
		if(v==son[u]||v==f[u])continue;
		dfs2(v,v);
	}
	return;
}
int LCA(int x,int y){
	while(Top[x]!=Top[y]){
		if(dep[Top[x]]<dep[Top[y]])swap(x,y);
		x=f[Top[x]];
	}
	if(dep[x]>dep[y])return y;
	return x;
}
int len(int x,int y){
	int lc=LCA(x,y);
	return dep[x]+dep[y]-2*dep[lc]+1;
}
int d[N];
vector<int>vl[N];
int pd(int x,int y){
	if(vl[x].size()==0&&vl[y].size()==0)return 2;
	for(int i=0;i<vl[x].size();i++){
		if(vl[y].size()<i+1)return 1;
		int k=pd(vl[x][i],vl[y][i]);
		if(k==1)return 1;
		if(k==3)return 3;
	}
	if(vl[x].size()>vl[y].size())return 1;
	if(vl[x].size()==vl[y].size())return 2;
	return 3;
}
void Dfs(int u,int fa){
	vector<int>l;
	for(int i=0;i<g[u].size();i++){
		int v=g[u][i];
		if(v==fa)continue;
		Dfs(v,u);
		l.push_back(v);
	}
	for(int i=0;i<l.size();i++){
		for(int j=l.size()-1;j>0;j--){
			if(pd(l[j],l[j-1])==1)swap(l[j],l[j-1]);
		}
	}
	for(int i=0;i<l.size();i++) vl[u].push_back(l[i]);
	return;
}
void sl(){
	n=read();
	for(int i=1;i<n;i++){
		int u,v;
		u=read(),v=read();
		g[u].push_back(v);
		g[v].push_back(u);
		d[u]++;
		d[v]++;
	}
	if(c!=1&&c!=2){
		int m=read();
		for(int i=1;i<=m;i++){
			int s,t,ox,oy,r;
			s=read();
			t=read();
			ox=read();
			oy=read();
			r=read();
			Dfs(s,0);
			int sum=1;
			for(int j=1;j<=n;j++){
				if(j==t)continue;
				if(pd(t,j)==3)sum++;
			}
			if(sum<=r)cout<<1<<"\n";
			else cout<<0<<"\n";
			for(int j=1;j<=n;j++)vl[j].clear();
		}
		
		return;
	}	
	int rt=0;
	for(int i=1;i<=n;i++){
		if(d[i]==n-1){
			rt=i;
			break;
		}
	}
	dfs(1,0);
	dfs2(1,1);
	if(rt){
		int m=read();
		for(int i=1;i<=m;i++){
			int s,t,ox,oy,r;
			s=read();
			t=read();
			ox=read();
			oy=read();
			r=read();
			if(s==t){
				cout<<1<<"\n";
				continue;
			}
			if(r>2){
				int L=1;
				if(ox) L=len(s,t);
				int R=1;
				if(oy) R=len(s,t);
				cout<<L*R<<"\n";
				continue;
			}
			if(r==1){
				if(!ox&&!oy){
					if(s==t)cout<<1<<"\n";
					else cout<<0<<"\n";
				}
				else if(ox&&!oy){
					cout<<1<<"\n";
				}
				else if(!ox&&oy){
					cout<<1<<"\n";
				}
				else{
					cout<<len(s,t)<<"\n";
				}
				continue;
			}
			if(r==2){
				vector<int>x;
				vector<int>y;
				if(ox){
					x.push_back(s);
					x.push_back(t);
					if(s!=rt&&t!=rt) x.push_back(rt);
				}
				if(!ox) x.push_back(s);
				if(oy){
					y.push_back(s);
					y.push_back(t);
					if(s!=rt&&t!=rt) y.push_back(rt);
				}
				int ans=0;
				if(!oy) y.push_back(t);
				for(int j=0;j<x.size();j++){
					int X=x[j];
					for(int k=0;k<y.size();k++){
						int Y=y[k];
						if(X==rt||Y==rt)ans++;
						else if(X==Y)ans++;
					}
				}
				cout<<ans<<"\n";
				continue;
			}
		}
		return;
	}
	int m=read();
	for(int i=1;i<=m;i++){
		int s,t,ox,oy,r;
		s=read();
		t=read();
		ox=read();
		oy=read();
		r=read();
		if(s==t){
			cout<<1<<"\n";
			return ;
		}
		if(r==1){
			if(!ox&&!oy){
				if(s==t)cout<<1<<"\n";
				else cout<<0<<"\n";
			}
			else if(ox&&!oy){
				cout<<1<<"\n";
			}
			else if(!ox&&oy){
				cout<<1<<"\n";
			}
			else{
				cout<<len(s,t)<<"\n";
			}
			continue;
		}
		
	}
	return;
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=read();
	sl();
	return 0;
}
