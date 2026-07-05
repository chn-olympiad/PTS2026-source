#include<bits/stdc++.h>
using namespace std;
inline int _(){
	int f=1,x=0;
	char ch=getchar();
	while(ch<'0'||ch>'9'){
		if(ch=='-')f=-f;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9') {
		x=x*10+ch-'0';
		ch=getchar();
	}
	return f*x;
}
inline void __(long long x,int opt){
	char ch[185];
	int top=0;
	if(x<0)putchar('-'),x=-x;
	do{
		ch[++top]=x%10+'0';
		x/=10;
	}while(x);
	for(int i=top;i>=1;i--)putchar(ch[i]);
	if(opt==1)putchar(' ') ;
	if(opt==2)putchar('\n');
}
int c;
int n;
int u,v;
vector<int>V[100005];
int m;
int s,t,ox,oy,r;
void _4pts(){
	int rt=0;
	for(int i=1;i<=n;i++)if(V[i].size()>1)rt=i;
	if(n==2)rt=1;
	while(m--){
		s=_();t=_();ox=_();oy=_();r=_();
		vector<int>vx,vy;vx.clear();vy.clear();
		if(ox==0)vx.push_back(s);
		else{
			if(s==t)vx.push_back(s);
			else if(s==rt||t==rt)vx.push_back(s),vx.push_back(t);
			else vx.push_back(s),vx.push_back(rt),vx.push_back(t);
		}
		if(oy==0)vy.push_back(t);
		else{
			if(s==t)vy.push_back(t);
			else if(s==rt||t==rt)vy.push_back(s),vy.push_back(t);
			else vy.push_back(s),vy.push_back(rt),vy.push_back(t);
		}
		long long ans=0;
		for(auto x:vx)for(auto y:vy){
			if(x==rt){
				if(y==rt)ans+=(r>=1);
				else ans+=(r>=2);
			}		
			else{
				if(y==x)ans+=(r>=1);
				else if(y==rt)ans+=(r>=2);
				else ans+=(r>=3);
			}
		}
		__(ans,2);
	}
	exit(0);
}
int dep[100005];
int f[100005][20];
int loog[100005];
int siz[100005],dfn[100005],tot,rdfn[100005],mxsiz[100005];
void dfs(int u,int fa){
	dep[u]=dep[fa]+1;
	f[u][0]=fa;dfn[u]=++tot;
	siz[u]=1;
	for(int i=1;i<=loog[n];i++)f[u][i]=f[f[u][i-1]][i-1];
	for(auto to:V[u]){
		if(to==fa)continue;
		dfs(to,u);
		siz[u]+=siz[to];
		mxsiz[u]=max(mxsiz[u],siz[to]);
	}
	mxsiz[u]=max(mxsiz[u],n-siz[u]);
	rdfn[u]=tot;
}
int lca(int x,int y){
	if(dep[x]<dep[y])swap(x,y);
	for(int i=loog[n];i>=0;i--)if(dep[f[x][i]]>=dep[y])x=f[x][i];
	if(x==y)return x;
	for(int i=loog[n];i>=0;i--)if(f[x][i]!=f[y][i])x=f[x][i],y=f[y][i];
	return f[x][0];
}
int getdis(int x,int y){
	int l=lca(x,y);
	return dep[x]+dep[y]-dep[l]-dep[l];
}
void _4pts_2(){
	while(m--){
		s=_();t=_();ox=_();oy=_();r=_();
		long long ans=0;
		if(ox==0&&oy==0)ans+=(s==t);
		else if(ox==1&&oy==1)ans+=getdis(s,t)+1;
		else if(ox==0&&oy==1)ans++;
		else if(ox==1&&oy==0)ans++;
		__(ans,2);
	}
}
void _8pts(){
	while(m--){
		s=_();t=_();ox=_();oy=_();r=_();
		long long ans=0;
		if(s==t)ans++;
		else{
			if(f[s][0]==t){
				if(n-siz[s]==mxsiz[s])ans++;
			}
			else if(f[t][0]==s){
				if(siz[t]==mxsiz[s])ans++;
			}
		}
		__(ans,2);
	}
}
int main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=_();
	n=_();
	for(int i=1;i<n;i++){
		u=_();v=_();
		V[u].push_back(v);
		V[v].push_back(u);
	}
	m=_();
	if(c==1)_4pts();
	loog[0]=-1;
	for(int i=1;i<=n;i++)loog[i]=loog[i>>1]+1;
	dfs(1,0);
	if(c==2)_4pts_2();
	if(c==3||c==4)_8pts();
}

