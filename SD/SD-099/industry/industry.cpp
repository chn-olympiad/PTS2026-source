#include<bits/stdc++.h>
using namespace std;
#define int long long
const int cN=(1<<15)+10;
char buf[cN],obuf[cN],*p1=buf,*p2=buf,*O=obuf;int cL=1<<15;
#define gc() (p1==p2&&(p2=(p1=buf)+fread(buf,1,cL,stdin),p1==p2)?EOF:*p1++)
#define pc(x) (O-obuf==cL&&(flush(),0)?:*O++=x)
#define rd read()
#define flush() (fwrite(obuf,1,O-obuf,stdout),O=obuf)
int read(int u=0,char c=gc(),bool f=false){
	for(;!isdigit(c);c=gc()) f|=c=='-';
	for(;isdigit(c);c=gc()) u=(u<<1)+(u<<3)+(c^'0');
	return f?-u:u;
}void wt(int x){
	if(x<0) pc('-'),x=-x;
	if(x>9) wt(x/10);
	pc((x%10)^'0');
}void wt(int x,char c){wt(x),pc(c);}
const int N=1e5+10,logN=18;
int c,n,m,cnt[N],o,dep[N],f[N][logN];
vector<int>e[N];
bool check(int s,int t,int r){
	if(s==o){
		if(t==o) return (1<=r);
		else return (2<=r);
	}else{
		if(t==s) return (1<=r);
		else if(t==o) return (2<=r);
		else return (3<=r);
	}
}
void dfs(int x,int fa){
	f[x][0]=fa;dep[x]=dep[fa]+1;
	for(int i=1;i<=17;i++) f[x][i]=f[f[x][i-1]][i-1];
	for(int i:e[x]) if(i!=fa) dfs(i,x);
}int lca(int x,int y){
	if(dep[x]<dep[y]) swap(x,y);
	for(int i=17;i>=0;i--) if(dep[f[x][i]]>=dep[y]) x=f[x][i];
	if(x==y) return x;
	for(int i=17;i>=0;i--) if(f[x][i]!=f[y][i]) x=f[x][i],y=f[y][i];
	return f[x][0];
}
main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	c=rd;n=rd;
	for(int i=1;i<n;i++){
		int u=rd,v=rd;
		e[u].push_back(v);
		e[v].push_back(u);
		cnt[u]++;cnt[v]++;
	}for(int i=1;i<=n;i++) if(cnt[i]==n-1) o=i;m=rd;
	dfs(1,1);
	while(m--){
		int s=rd,t=rd,ox=rd,oy=rd,r=rd,cnt=0;
		if(r==1){
			if(ox==0&&oy==0) cnt=(s==t);
			else if(ox==1&&oy==1) cnt=dep[s]+dep[t]-2*dep[lca(s,t)]+1;
			else cnt=1;
		}
		else if(ox==0&&oy==0) cnt=check(s,t,r);
		else if(ox==1&&oy==1){
			if(s==t) cnt=check(s,t,r);
			else if(s==o||t==o) cnt=check(s,s,r)+check(s,t,r)+check(t,t,r)+check(t,s,r);
			else cnt=check(s,s,r)+check(s,t,r)+check(t,t,r)+check(t,s,r)+check(s,o,r)+check(o,t,r)+check(t,o,r)+check(o,s,r)+check(o,o,r);
		}else if(ox==0){
			if(s==t) cnt=check(s,t,r);
			else if(s==o||t==o) cnt=check(s,s,r)+check(s,t,r);
			else cnt=check(s,s,r)+check(s,t,r)+check(s,o,r);
		}else{
			if(s==t) cnt=check(s,t,r);
			else if(s==o||t==o) cnt=check(s,t,r)+check(t,t,r);
			else cnt=check(s,t,r)+check(t,t,r)+check(o,t,r);
		}wt(cnt,'\n');
	}
	return flush(),0;
}/*
0
3
1 2
2 3
6
1 2 0 0 2
1 3 0 0 2
2 3 0 0 2
2 1 0 0 2
3 1 0 0 2
3 2 0 0 2
1
0
1
1
0
1
*/
