#include<bits/stdc++.h>
#include "starmap.h"
#define eb emplace_back
#define Mp make_pair
#define il inline
#define fi first
#define se second
#define gc getchar
#define pc putchar
#define mems(x,y) memset(x,y,sizeof x)
#define rep(i,x,y) for(int i=(x);i<=(y);i++)
#define drep(i,x,y) for(int i=(x);i>=(y);i--)
#define go(i,u) for(int i=head[u];i;i=e[i].nxt)
using namespace std;
typedef long long ll;
typedef pair<int,int> pii;
const int N=507,M=-1,inf=0x3f3f3f3f,mod=0;
const ll INF=1ll*inf*inf;
int n,m,deg[N];
bool mp[N][N];
void starmap(int n,int m,int k,int p,std::vector<int> u,std::vector<int> v){
	rep(i,1,n){
		rep(j,1,n){
			mp[i][j]=0;
		}
		deg[i]=0;
	}
	rep(i,0,m-1){
		deg[u[i]]++,deg[v[i]]++;
		mp[u[i]][v[i]]=1;
	}
	if(k==3){
		vector<int> vec;
		rep(i,1,n){
			if((n-1-deg[i])&1){
				vec.eb(i);
			}
		}
		report(n*(n-1)/2-vec.size()/2);
		while(vec.size()){
			int x=vec.back();vec.pop_back();
			int y=vec.back();vec.pop_back();
			mp[y][x]^=1;
		}
		for(int i=1;i<n;i+=2){
			int u=i,v=i+1;
			vector<int> le;
			rep(j,i+2,n){
				if(!mp[u][j]){
					vector<int> ask;
					ask.eb(u),ask.eb(v),ask.eb(j);
					invert(ask);
					mp[u][j]^=1,mp[v][j]^=1,mp[u][v]^=1;
				}
				if(!mp[v][j]){
					le.eb(j);
				}
			}
			while(le.size()){
				int x=le.back();le.pop_back();
				int y=le.back();le.pop_back();
				vector<int> ask;
				ask.eb(x),ask.eb(y),ask.eb(v);
				invert(ask);
				mp[v][x]^=1,mp[v][y]^=1,mp[y][x]^=1;
			}
		}
	}else{
//		queue<int> q;
//		rep(i,1,n){
//			int t=n-i;
//			rep(i,0,n){
//				dp[i]=-1;
//			}
//			rep(s,0,n){
//				if(~dp[s]){
//					continue;
//				}
//				frm[s]=s;
//				q.push(dp[s]=s);
//				while(q.size()){
//					int u=q.front();
//					q.pop();
//					rep(i,0,k){
//						if(t-u>=i&&u>=i){
//							int v=u-i+(t-i);
//							if(~dp[v]){
//								continue;
//							}
//							dp[v]=dp[u],frm[v]=u;
//							q.push(v);
//						}
//					}
//				}
//			}
//			int cnt=0;
//			rep(j,i+1,n){
//				if(!mp[i][j]){
//					cnt++;
//				}
//			}
//			
//		}
		report(n*(n-1)/2);
	}
}
void init(int c,int t){
	
}
