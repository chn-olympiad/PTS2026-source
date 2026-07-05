#include<bits/stdc++.h>
#define pb push_back
using namespace std;
int C,T;
void init(int c,int t){C=c;}
const int vsz=500;
const int esz=vsz*(vsz-1)/2;
int N,M,K,P,U[esz+5],V[esz+5];
int cnt,o[8+5][8+5];
bitset<75>b[30];
int f[30],g[30],tot;
#include"starmap.h"
//void invert(vector<int>v){
//	for(int i=0;i<v.size();i++) printf("%d ",v[i]);
//	putchar('\n');
//}
//void report(int x){
//	printf("%d\n",x);
//}
void add(int x,int id){
	bitset<75>p;
	p.reset();p[id]=1;
	for(int i=cnt-1;~i;i--)
		if(x&(1<<i)){
			if(f[i]) x^=f[i],p^=b[i];
			else{f[i]=x,b[i]=p,g[++tot]=i;break;}
		}
}
int ns[8+5],sc,s[75][8+5],oc,sum[75];
void dfs(int x){
	if(x==N+1){
		if(sc!=K) return;
		sum[oc]=0;
		for(int i=1;i<sc;i++)
			for(int j=i+1;j<=sc;j++)
				sum[oc]|=(1<<o[ns[i]][ns[j]]);
		for(int i=1;i<=K;i++)
			s[oc][i]=ns[i];
		add(sum[oc],oc),++oc;
		return;
	}
	dfs(x+1);
	ns[++sc]=x;
	dfs(x+1);
	--sc;
}
bool qry(int x){
	for(int i=cnt-1;~i;i--)
		if(x&(1<<i)){
			if(f[i]) x^=f[i];
			else return 0;
		}
	return 1;
}
int fr,ans;
int pc(int x){
	return __builtin_popcount(x);
}
void print(int x){
	report(pc(fr^x));
	bitset<75>p;
	p.reset();
	for(int i=cnt-1;~i;i--) 
		if(x&(1<<i)) x^=f[i],p^=b[i];
	for(int i=0;i<oc;i++)
		if(p[i]){
			vector<int>v;
			for(int j=1;j<=K;j++)
				v.pb(s[i][j]);
			invert(v);
		}
}
int mx,mxpc,cpc;
void dfs1(int x,int s){
	if(x==tot+1){
		cpc=pc(fr^s);
		if(cpc>mxpc) mx=s,mxpc=cpc;
		return;
	}
	dfs1(x+1,s);
	dfs1(x+1,s^f[g[x]]);
}
int lm;
bool fd;
void dfs2(int x,int c,int s){
	if(fd) return;
	if(x==cnt){
		if(qry(fr^s)) fd=1,mx=fr^s;
		return;
	}
	if(x-c!=cnt-lm) dfs2(x+1,c,s);
	if(c!=lm) dfs2(x+1,c+1,s|(1<<x));
}
int tou[esz+5],tov[esz+5];
void solve1(){
	cnt=tot=fr=mxpc=oc=fd=0;
	for(int i=1;i<N;i++)
		for(int j=i+1;j<=N;j++){
			tou[cnt]=i;
			tov[cnt]=j;
			o[i][j]=cnt;
			++cnt;
		}
	for(int i=0;i<cnt;i++) f[i]=0,b[i].reset();
	for(int i=0;i<M;i++) fr|=(1<<o[U[i]][V[i]]);
	dfs(1);
	if(tot<=10) dfs1(1,0);
	else{
		for(lm=cnt;~lm;lm--){
			dfs2(0,0,0);
			if(fd) break;
		}
	}
	print(mx);
}
void starmap(int n,int m,int k,int p,vector<int>u,vector<int>v){
	N=n,M=m,K=k,P=p;
	for(int i=0;i<m;i++) U[i]=u[i],V[i]=v[i];
	if(C<=2) solve1();
}
//int main(){
//	scanf("%d%d",&C,&T);
//	while(T--){
//		scanf("%d%d%d%d",&N,&M,&K,&P);
//		for(int i=0;i<M;i++) scanf("%d%d",&U[i],&V[i]);
//		if(C<=2) solve1();
//	}
//	return 0;
//}
