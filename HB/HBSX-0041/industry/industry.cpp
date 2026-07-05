#include<iostream>
#include<cstdio>
#include<cstring>
#include<vector>
#include<algorithm>
#include<bitset>
using namespace std;
const int N=1e5+5;
int read(){
	int res=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9'){
		res=(res<<3)+(res<<1)+ch-'0';
		ch=getchar();
	}
	return res*f;
}
int n;
int h[N],e[N*2],ne[N*2],idx;
void add(int a,int b){
	e[idx]=b,ne[idx]=h[a],h[a]=idx++;
}
int deg[N];

void solve_A(){
	int s=read(),t=read(),ox=read(),oy=read(),r=read(),ans=0;
	int ct=0;
	for(int i=1;i<=n;i++){
		if(deg[i]>1){
			ct=i;
			break;
		}
	}
	vector<int> sx,sy;
	sx.push_back(s);
	if(ox==1){
		sx.push_back(t);
		if(deg[s]==deg[t]) sx.push_back(ct);
	}
	sy.push_back(t);
	if(oy==1){
		sy.push_back(s);
		if(deg[s]==deg[t]) sy.push_back(ct);
	}
	for(int i=0,x,y,f;i<(int)sx.size();i++){
		x=sx[i];
		for(int j=0;j<(int)sy.size();j++){
			y=sy[j];
			if(x==ct){
				if(y==ct) f=1;
				else f=2;
			}else{
				if(y==x) f=1;
				else if(y==ct) f=2;
				else f=3;
			}
			if(f<=r){
				ans++;
			}
		}
	}
	printf("%d\n",ans);
}
int dep[N];
void dfs_dep(int u,int la){
	dep[u]=dep[la]+1;
	for(int i=h[u],v;i!=-1;i=ne[i]){
		v=e[i];
		if(v==la) continue;
		dfs_dep(v,u);
	}
}
void solve_2(){
	int s=read(),t=read(),ox=read(),oy=read(),r=read();
	if(ox==0&&oy==0) printf("%d\n",(s==t));
	else if(ox+oy==1) printf("1\n");
	else{
		dfs_dep(s,r-1);
		printf("%d\n",dep[t]);
	}
}
struct mSet{
	vector<int> a;
};
vector<mSet> T,a;
int id[N],pos[N],f0[N],tot;
int cmp(mSet x,mSet y){
	int p=x.a.size(),q=y.a.size();
	if(p==q){
		bool flag=true;
		for(int i=0;i<p;i++){
			if(cmp(T[x.a[i]],T[y.a[i]])!=0){
				flag=false;
				break;
			}
		}
		if(flag) return 0;
	}
	for(int i=0;i<min(p,q);i++){
		if(cmp(T[x.a[i]],T[y.a[i]])==0) continue;
		return cmp(T[x.a[i]],T[y.a[i]]);
	}
	if(p>q) return 1;
	return -1;
}
bool comp(mSet x,mSet y){
	return (cmp(x,y)==-1);
}
bool comp2(int x,int y){
	return (cmp(T[id[x]],T[id[y]])==1);
}
bitset<3000> son[3000];
int fa[N];
void dfs1(int u,int la){
	fa[u]=la;
	son[u].reset();
	son[u].set(u);
	for(int i=h[u],v;i!=-1;i=ne[i]){
		v=e[i];
		if(v==la) continue;
		dfs1(v,u);
		son[u]|=son[v];
	}
}
void dfs2(int u){
	if(!son[u].any()){
		id[u]=0;
		return;
	}
	a[u].a.resize(0);
	for(int i=h[u],v;i!=-1;i=ne[i]){
		v=e[i];
		if(v==fa[u]) continue;
		dfs2(v);
	}
	for(int i=1;i<=n;i++){
		if(son[u][i]&&i!=u) a[u].a.push_back(id[i]);
	}
	sort(a[u].a.begin(),a[u].a.end(),comp2);
	T[++tot]=a[u];
	id[u]=tot;
}
void solve_00(){
	int s=read(),t=read(),ox=read(),oy=read(),r=read();
	T.clear();
	a.resize(N);
	T.resize(N);
	mSet z;
	z.a.resize(ox);
	tot=0;
	dfs1(s,0);
	dfs2(s);
	/*for(int i=1;i<=n;i++){
		printf("%d:",i);
		for(int j=0;j<(int)a[i].a.size();j++) printf("%d ",a[i].a[j]);
		puts("");
	}*/
	int f=1;
	for(int z=1;z<=n;z++){
		if(t!=z&&cmp(a[z],a[t])==1) f++;
	}
	if(f<=r) printf("1\n");
	else printf("0\n");
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	int c=read();
	n=read();
	memset(h,-1,sizeof h);
	for(int i=1,x,y;i<n;i++){
		x=read(),y=read();
		deg[x]++,deg[y]++;
		add(x,y),add(y,x);
	}
	int m=read();
	while(m--){
		if(c<=1) solve_A();
		else if(c==2) solve_2();
		else solve_00();
	}
	return 0;
}
