#include<bits/stdc++.h>
#define int long long
#define pb push_back
#define fr first
#define sc second
#define ls(p) (p<<1ll)
#define rs(p) ((p<<1ll)|1ll)
using namespace std;
typedef pair<int,int> pii;

int read(){
	int x=0,f=1;
	char ch=getchar();
	while(ch>'9'||ch<'0'){
		if(ch=='-')  f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		x=x*10ll+ch-'0';
		ch=getchar();
	}
	return x*f;
}
int const N=1e5+5,INF=1e18,mod=998244353;
int n,m,cnt,ans,c,qaq;
vector<int> g[N];
void juhua(){
	ans=0;
	int s=read(),t=read(),ox=read(),oy=read(),r=read();
    
}
/*
排名第一肯定是根节点
我们考虑菊花图
分讨
当你的中心作为根节点时
y是中心则为1 否则为2
当你的中心不作为根节点时
y作为根节点为1 作为中心为2 作为其他为3
考虑r1 iff x=y ans++
那我们可以直接看路径有没有重复 
*/


int f[N][25],dep[N];
void dfs(int u,int fa){
	f[u][0]=fa;
	dep[u]=dep[fa]+1;
	for(int i=1;i<=20;i++){
		f[u][i]=f[f[u][i-1]][i-1];
	}
	for(auto ed:g[u]){
		if(ed!=fa)
		dfs(ed,u);
	}
}
int lca(int x,int y){
	int res=0;
	if(dep[x]>dep[y])  swap(x,y);
	if(x==y)  return 0;
	for(int i=20;i>=0;i--){
		if(dep[x]+(1ll<<i)<=dep[y]){
			y=f[y][i];
			res+=(1ll<<i);
		}
	}
	if(x==y)  return res;
	for(int i=20;i>=0;i--){
		if(f[x][i]!=f[y][i]){
			x=f[x][i];
			y=f[y][i];
			res+=(1ll<<i)*2;
		}
	}
	res+=2;
	return res;
}
//int lca(int x,int y){
//	int res=0;
//	while(x!=y){
//		if(dep[x]<dep[y])  swap(x,y);
//		x=f[x][0];
//		res++;
//	}
//	return res;
//}
void rrr(){
	int s=read(),t=read(),ox=read(),oy=read(),r=read();
	if(ox==0&&oy==0){
		if(s==t)  cout<<1<<'\n';
		else cout<<0<<'\n';
		return;
	} 
	if(ox+oy==1){
		cout<<1<<'\n';
		return;
	}
	cout<<lca(s,t)+1<<'\n';
}
void sol(){
	cout<<"0\n";
	return;
}
int num[N];
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=read();
	n=read();
	for(int i=1;i<n;i++){
		int u=read(),v=read();
		g[u].pb(v);
		g[v].pb(u);
		num[u]++;
		num[v]++;
		if(num[u]>=2){
			qaq=u;
		}
		if(num[v]>=2){
			qaq=v;
		}
	}
	if(c==2){
		dfs(1,0);
	}
	m=read();
	while(m--){
		if(c==2)  rrr();
		else sol();
	}
	return 0;
}

