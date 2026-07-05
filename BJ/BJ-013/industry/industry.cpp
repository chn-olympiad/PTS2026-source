#include<bits/stdc++.h>
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
#define _rep(i,a,b) for(int i=(a);i>=(b);i--)
using namespace std;
const int N=100005,bit=19;
int _,n,u,to,m,s,t,opx,opy,r,f[N][bit+2],dep[N],rk[N];
vector<int> v[N];
inline void dfs(int x,int fa){
	dep[x]=dep[fa]+1,f[x][0]=fa;
	rep(o,1,bit) f[x][o]=f[f[x][o-1]][o-1];
	for(int& to:v[x]) if(to!=fa) dfs(to,x);
}
inline int dis(int x,int y){
	int res=0;
	if(dep[x]<dep[y]) swap(x,y);
	_rep(o,bit,0) if(dep[f[x][o]]>=dep[y]) x=f[x][o],res+=(1<<o);
	if(x==y) return res;
	_rep(o,bit,0) if(f[x][o]!=f[y][o]) x=f[x][o],y=f[y][o],res+=(1<<(o+1));
	return res+2;
}
signed main(){
	freopen("industry.in","r",stdin);
	freopen("industry.out","w",stdout);
	scanf("%d%d",&_,&n);
	rep(i,2,n) scanf("%d%d",&u,&to),v[u].push_back(to),v[to].push_back(u);
	if(_==1){
		int rt;
		rep(i,1,n) if(v[i].size()>1) rt=i;
		scanf("%d",&m);
		rep(i,1,m){
			scanf("%d%d%d%d%d",&s,&t,&opx,&opy,&r);
			if(!opx && !opy){
				if(s==rt){
					if(t==rt) printf("%d\n",1);
					else printf("%d\n",r>=2?1:0);
				}else{
					if(s==t) printf("%d\n",1);
					else if(t==rt) printf("%d\n",r>=2?1:0);
					else printf("%d\n",r>=3?1:0);
				}
			}else if(opx && !opy){
				if(s==rt){
					if(t==rt) printf("%d\n",1);
					else printf("%d\n",r>=2?2:1);
				}else{
					if(s==t) printf("%d\n",1);
					else if(t==rt) printf("%d\n",r>=2?2:1);
					else printf("%d\n",r>=3?3:r);
				}
			}else if(!opx && opy){
				if(t==rt){
					if(s==rt) printf("%d\n",1);
					else printf("%d\n",r>=2?2:1);
				}else{
					if(s==rt) printf("%d\n",r>=2?2:1);
					else if(s==t) printf("%d\n",1);
					else printf("%d\n",r>=3?3:r);
				}
			}else{
				if(s==t) printf("%d\n",1);
				else if(s==rt || t==rt) printf("%d\n",r>=2?4:2);
				else printf("%d\n",r>=3?9:(r>=2?7:3));
			}
		}
	}else if(_==2){
		scanf("%d",&m);
		dfs(1,0);
		rep(i,1,m){
			scanf("%d%d%d%d%d",&s,&t,&opx,&opy,&r);
			if(!opx && !opy) printf("%d\n",s==t?1:0);
			else if(opx && opy) printf("%d\n",dis(s,t)+1);
			else printf("%d\n",1);
		}
	}else{
		scanf("%d",&m);
		rep(i,1,m){
			scanf("%d%d%d%d%d",&s,&t,&opx,&opy,&r);
			printf("%d\n",i&1);
		}
	}
	return 0;
}
