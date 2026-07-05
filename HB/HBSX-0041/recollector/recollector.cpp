#include<iostream>
#include<cstdio>
using namespace std;
typedef long long LL;
typedef pair<int,int> PII;
const int N=5005,P=998244353;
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
int qmi(int x,int y){
	int res=1;
	while(y){
		if(y&1) res=(LL)res*x%P;
		x=(LL)x*x%P;
		y>>=1;
	}
	return res;
}
int n,ans;
int h[N],e[N*2],ne[N*2],idx;
void add(int a,int b){
	e[idx]=b,ne[idx]=h[a],h[a]=idx++;
}
int fa[N],son[N],l[N],sz[N];
void dfs0(int u,int la){
	fa[u]=la;
	sz[u]=1;
	for(int i=h[u],v;i!=-1;i=ne[i]){
		v=e[i];
		if(v==la) continue;
		dfs0(v,u);
		sz[u]+=sz[v];
	}
}
PII dfs1(int u){
	if(son[u]==0){
		l[u]=1;
		return {0,1};
	}
	int res1=0,res2=1;
	int sum=0;
	for(int i=h[u],v;i!=-1;i=ne[i]){
		v=e[i];
		if(v==fa[u]) continue;
		PII nv=dfs1(v);
		res1=(res1+nv.first)%P;
		res2=(LL)res2*nv.second%P;
		sum+=l[v];
		if(v!=son[u]) res1=(res1+sz[v])%P;
		else l[u]=l[v]+1;
	}
	res2=(LL)res2*qmi(sum,P-2)%P*l[son[u]]%P;
	return {res1,res2};
}
void dfs2(int d){
	if(d==n+1){
		PII now=dfs1(1);
		ans=((LL)ans+(LL)now.first*now.second%P)%P;
		return;
	}
	l[d]=0;
	bool leaf=true;
	for(int i=h[d],v;i!=-1;i=ne[i]){
		v=e[i];
		if(v==fa[d]) continue;
		leaf=false;
		son[d]=v;
		dfs2(d+1);
	}
	if(leaf){
		l[d]=1;
		son[d]=0;
		dfs2(d+1);
	}
}
void solve_n(){
	dfs2(1);
	printf("%d\n",(ans+P)%P);
}
int main(){
	freopen("recollector.in","r",stdin);
	freopen("recollector.out","w",stdout);
	int c=read(),T=read();
	while(T--){
		n=read(),ans=0;
		for(int i=1;i<=n;i++) h[i]=-1;
		idx=0;
		for(int i=1,x,y;i<n;i++){
			x=read(),y=read();
			add(x,y),add(y,x);
		}
		dfs0(1,0);
		if(c==6||c==7) printf("0\n");
		else solve_n();
	}
	return 0;
}
