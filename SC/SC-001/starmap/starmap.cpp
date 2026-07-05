#include "starmap.h"
#include <cstdio>
#include <vector>
using namespace std;
const int N=505;
int n,m,p,tid,len,arr[N*N],cur[N]; vector<int> tmp;
bool a[N][N],bj[N],deg[N],been[N][N];
void init(int c,int t){ tid=c; }
void dfs1(int u){
	if(bj[u]) return ; else bj[u]=1;
	for(int i=1;i<=n;i++) if(a[u][i]&&!bj[i]) dfs1(i);
}
void operate(int u1,int u2,int u3,int u4){
	for(int i=2,j=1;i<p;j++) if(j!=u1&&j!=u2&&j!=u3&&j!=u4) tmp[i++]=j;
	tmp[0]=u1,tmp[1]=u2,invert(tmp),a[u1][u2]^=1,a[u2][u1]^=1;
	tmp[0]=u2,tmp[1]=u3,invert(tmp),a[u2][u3]^=1,a[u3][u2]^=1;
	tmp[0]=u3,tmp[1]=u4,invert(tmp),a[u3][u4]^=1,a[u4][u3]^=1;
	tmp[0]=u4,tmp[1]=u1,invert(tmp),a[u4][u1]^=1,a[u1][u4]^=1;
}
void dfs2(int u){
	for(int i=cur[u];i<=n;i=cur[u]){
		cur[u]=i+1;
		if(!a[u][i]||been[u][i]) continue;
		been[u][i]=been[i][u]=1,dfs2(i);
	}
	arr[++len]=u;
}
void starmap(int _n,int _m,int _k,int _p,vector<int> _u,vector<int> _v){
	int i,j,k,x,s1,s2;
	n=_n,m=_m,p=_k,tmp.resize(p);
	for(i=1;i<=n;i++)
		for(j=1;j<=n;j++) a[i][j]=(i!=j);
	for(i=0;i< m;i++) a[_u[i]][_v[i]]=a[_v[i]][_u[i]]=0;
	for(i=1;i<=n;i++) deg[i]=0;
	for(i=1;i<=n;i++)
		for(j=1;j<=n;j++) deg[i]^=a[i][j];
	m=n*(n-1)/2-m;
	if((p&1)&&!(p*(p-1)/2&1)){
		for(s1=0,i=1;i<=n;i++) s1+=deg[i];
		if(!s1){
			report(n*(n-1)/2-(m&1)*3);
			if(m&1)
				for(i=1;i<=3;i++)
					for(j=1;j<=3;j++)
						if(i!=j) a[i][j]^=1;
		}else{
			report(n*(n-1)/2-s1/2-((m+s1/2)&1));
			bool lft=(m+s1/2)&1;
			for(s1=0,i=1;i<=n;i++){
				if(!deg[i]) continue;
				if(!s1){ s1=i; continue; }
				if(!lft){ a[s1][i]^=1,a[i][s1]^=1,s1=0; continue; }
				s2=(i<n)?(i+1):((s1>1)?(s1-1):(i-1)),lft=0;
				a[s1][s2]^=1,a[s2][s1]^=1,a[s2][i]^=1,a[i][s2]^=1,s1=0;
			}
		}
	}else if(p&1){
		for(s1=0,i=1;i<=n;i++) s1+=deg[i];
		report(n*(n-1)/2-s1/2);
		for(s1=0,i=1;i<=n;i++){
			if(!deg[i]) continue;
			if(!s1){ s1=i; continue; }
			a[s1][i]^=1,a[i][s1]^=1,m++,s1=0;
		}
		if(m&1){
			for(i=0;i<p;i++) tmp[i]=i+1;
			invert(tmp);
			for(i=1;i<=p;i++)
				for(j=1;j<=p;j++) if(i!=j) a[i][j]^=1;
		}
	}else if(!(p*(p-1)/2&1)){
		report(n*(n-1)/2-(m&1));
		if(m&1) a[1][2]^=1,a[2][1]^=1,deg[1]^=1,deg[2]^=1;
		for(s1=0,i=1;i<=n;i++){
			if(!deg[i]) continue;
			if(!s1){ s1=i; continue; }
			for(j=1,k=1;j<p;k++) if(k!=s1&&k!=i) tmp[j++]=k;
			tmp[0]=s1,invert(tmp),tmp[0]=i,invert(tmp);
			for(j=1;j<p;j++) a[s1][tmp[j]]^=1,a[tmp[j]][s1]^=1;
			for(j=1;j<p;j++) a[i ][tmp[j]]^=1,a[tmp[j]][i ]^=1;
		}
	}else{
		report(n*(n-1)/2);
		if(m&1){
			for(i=0;i<p;i++) tmp[i]=i+1;
			invert(tmp);
			for(i=1;i<=p;i++)
				for(j=1;j<=p;j++) if(i!=j) a[i][j]^=1;
			for(i=1;i<=p;i++) deg[i]^=1;
		}
		for(s1=0,i=1;i<=n;i++){
			if(!deg[i]) continue;
			if(!s1){ s1=i; continue; }
			for(j=1,k=1;j<p;k++) if(k!=s1&&k!=i) tmp[j++]=k;
			tmp[0]=s1,invert(tmp),tmp[0]=i,invert(tmp);
			for(j=1;j<p;j++) a[s1][tmp[j]]^=1,a[tmp[j]][s1]^=1;
			for(j=1;j<p;j++) a[i ][tmp[j]]^=1,a[tmp[j]][i ]^=1;
		}
	}
	if(tid>=5&&tid<=7){
		for(i=1;i<=n;i++) bj[i]=0,cur[i]=1;
		for(i=1;i<=n;i++)
			for(j=1;j<=n;j++) been[i][j]=been[j][i]=0;
		for(i=1;i<=n;i++){
			if(bj[i]) continue;
			for(j=i;j<=n;j++) if(a[i][j]) break;
			if(j>n) continue;
			dfs1(i),len=0,dfs2(i);
			while(len>1){
				tmp[0]=arr[len],tmp[1]=arr[len-1],tmp[2]=arr[len-2],invert(tmp);
				if(arr[len]==arr[len-3]) len-=3;
				else arr[len-1]=arr[len],len--;
			}
		}
		return ;
	}
	if(tid>=5&&tid<=13||tid>=21) return ;
	for(i=1;i<=n;i++) bj[i]=0;
	for(x=1;x<=n;x++){
		for(i=x;i<=n;i++) if(a[x][i]) break;
		if(i<=n) break;
	}
	if(x>n) return ; else dfs1(x);
	for(i=x;i<=n;i++){
		if(bj[i]) continue;
		for(j=i;j<=n;j++) if(a[i][j]) break;
		if(j>n) continue; else dfs1(i);
		for(k=x;k<=n;k++) if(a[x][k]) break;
		operate(x,k,i,j);
	}
	for(i=1;i<=n;i++) cur[i]=1;
	for(i=1;i<=n;i++)
		for(j=1;j<=n;j++) been[i][j]=0;
	len=0,dfs2(x);
	while(len>5){
		if(arr[len]==arr[len-3]){
			operate(arr[len-1],arr[len-2],arr[len-3],arr[len-4]);
			if(arr[len-1]==arr[len-5]) arr[len-4]=arr[len],len-=4;
			else arr[len-3]=arr[len-1],arr[len-2]=arr[len],len-=2;
		}else{
			operate(arr[len],arr[len-1],arr[len-2],arr[len-3]);
			if(arr[len]==arr[len-4]) len-=4;
			else arr[len-2]=arr[len],len-=2;
		}
	}
	operate(arr[1],arr[2],arr[3],arr[4]);
}