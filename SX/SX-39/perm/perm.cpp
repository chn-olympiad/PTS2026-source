#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

#define For(i,x,y,...) for(int i=(x),##__VA_ARGS__;i<=(y);++i)
#define foR(i,x,y,...) for(int i=(x),##__VA_ARGS__;i>=(y);--i)
#define Rep(i,x,y,...) for(int i=(x),##__VA_ARGS__;i<(y);++i)
typedef long long ll;
#define me(s,x) memset(s,x,sizeof s)
#define fi first
#define se second
#define pb emplace_back
#define PII pair<int,int>
void init(int c,int t){
//	freopen("perm.in","r",stdin),freopen("perm.out","w",stdout);
	return;
}
const int N1=1005,N=3e4+5;
vector<int> q;
int p[N1][N1],weican[N1][N1];
bool vis[N],nt[N1][N1],bk[N1][N1],ca[N1][N1];
bool vnum[N];
struct node{
	int ct,id;
}cc[N];
struct no{
	int l,r;
}k[N];
int c,n,ctt;
vector<int> perm(int n){
	me(vis,0),me(p,0),me(nt,0),me(bk,0),me(vnum,0),me(ca,0),me(cc,0);
	ctt=0;
	cin>>n;
	For(i,0,n) q.pb(0);
	For(i,0,n) k[i]={0,N};
//	if(n<=10){
		Rep(i,0,n){
			Rep(j,i,n){
				query(l,r);
				For(l,i,j) nt[p[i][j]][l]=1;
				Rep(l,0,p[i][j]){
					if(k[l].r-k[l].l+1>j-i+1){
						k[l]={i,j};
					}
				}
			}
		}
		Rep(i,0,n)Rep(j,0,n){//dir num
			if(!nt[j][i]&&k[j].l<=i&&k[j].r>=i) ca[i][j]=1;
		}
		Rep(i,0,n){//num
			int cnt=0,ppp=0;
			For(u,k[i].l,k[i].r){
				if(nt[i][u]) continue;
				if(vis[u]) continue;
				ppp=u;
				cnt++;
			}
			if(cnt==1){
				q[ppp]=i;
				vis[ppp]=1;
				vnum[i]=1;
			}
		}
		Rep(i,0,n){//dir
			if(!vis[i]){
				int cccttt=0;
				Rep(j,0,n){//num
					if(ca[i][j]&&!vnum[j]){
						cccttt++;
						weican[i][++weican[i][0]]=j;
					}
				}
				cc[++ctt]={cccttt,i};
			}
		}
		sort(cc+1,cc+ctt+1,[](node x,node y){return x.ct<y.ct;});
		For(i,1,ctt){
			For(j,1,weican[cc[i].id][0]){
				if(!vnum[weican[cc[i].id][j]]){
					q[cc[i].id]=weican[cc[i].id][j];
					vnum[weican[cc[i].id][j]]=1;
					break;
				}
			}
		}
		return q;
//	}
}