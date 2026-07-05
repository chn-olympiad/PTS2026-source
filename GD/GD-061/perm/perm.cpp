#include "perm.h"
#include<bits/stdc++.h>
#define FL(i,a,b) for(int i=(a);i<=(b);i++)
#define FR(i,a,b) for(int i=(a);i>=(b);i--)
#define ll long long
#define ld long double
#define PII pair<int,int>
using namespace std;
const int MR = 10 + 5;
const int MAXN = 3e4 + 10;
int p[MR],mex[MR][MR],cnt[MR];
int qry[MAXN];
bool vis[MAXN];
bool A=0,B=0,C=0;

void init(int ID,int Num){
	if(ID==9||ID==10) A=1;
	if(ID==11||ID==12) B=1;
	if(ID==13||ID==14) C=1;
	return ;
}

std::vector<int> perm(int n){
	if(n<=10){
		vector<int>ans;
		FL(i,0,n-1) p[i]=i;
		FL(i,0,n-1) FL(j,i,n-1) mex[i][j]=query(i,j);
		do{
			bool fg=1;
			// FL(i,0,n-1) printf("%d ",p[i]);
			// puts("");
			FL(l,0,n-1){
				int now=0;
				FL(i,0,n) cnt[i]=0;
				FL(r,l,n-1){
					cnt[p[r]]++;
					while(cnt[now]) now++;
					// printf("(%d,%d) %d\n",l,r,now);
					if(now!=mex[l][r]){
						fg=0;
						break;
					}
				}
				if(!fg) break;
			}
			if(fg){
				ans.resize(n);
				FL(i,0,n-1) ans[i]=p[i];
				break;
			}
		}while(next_permutation(p,p+n));
		return ans;	
	}
	if(A){
		vector<int>ans;
		ans.resize(n);
		FL(i,0,n) vis[i]=0;
		FL(i,0,n-1) ans[i]=-1;
		ans[0]=0,vis[0]=1;
		FL(i,1,n-1) qry[i]=query(0,i);
		FL(i,2,n-1) if(qry[i]!=qry[i-1]) ans[i]=qry[i-1],vis[qry[i-1]]=1;
		int ps=1;
		FL(i,1,n-1){
			if(vis[i]) continue;
			while(ans[ps]>0) ps++;
			ans[ps]=i;
		}
		FL(i,0,n-1) assert(ans[i]!=-1&&ans[i]<=n-1&&ans[i]>=0);
		return ans;
	}
	if(B){
		vector<int>ans;
		ans.resize(n);
		FL(i,0,n) vis[i]=0;
		FL(i,0,n-1) ans[i]=-1;
		int l=0,r=n-1;
		while(l<r){
			int mid=(l+r)>>1;
			if(query(l,mid)>0) r=mid;
			else l=mid+1;
		}
		int L,R,nw;
		ans[l]=0,L=R=l,nw=1;
		while(L!=0||R!=n-1){
			if(L>0&&query(L-1,R)>nw) ans[L-1]=nw,L--;
			else ans[R+1]=nw,R++;
			nw++;
		}
		FL(i,0,n-1) assert(ans[i]!=-1&&ans[i]<=n-1&&ans[i]>=0);
		return ans;
	}
	// if(n<=100){
		vector<int>ans;
		ans.resize(n);
		FL(i,0,n) vis[i]=0;
		FL(i,0,n-1) ans[i]=-1;
		int l=0,r=n-1;
		while(l<r){
			int mid=(l+r)>>1;
			if(query(l,mid)>0) r=mid;
			else l=mid+1;
		}
		int L,R,nw,ps;
		ans[l]=0,vis[0]=1,L=R=l,nw=1;
		while(nw<=n-1){
			if(L>0&&query(0,R)>nw){
				l=0,r=L-1;
				while(l<r){
					int mid=(l+r+1)>>1;
					// printf("Typ1 (%d %d %d)\n",l,r,mid);
					if(query(mid,R)>nw) l=mid;
					else r=mid-1;
				}
			}
			else{
				l=R+1,r=n-1;
				while(l<r){
					int mid=(l+r)>>1;
					// printf("Typ2 (%d %d %d)\n",l,r,mid);
					if(query(L,mid)>nw) r=mid;
					else l=mid+1;
				}
			}
			ans[l]=nw,vis[nw]=1;
			L=min(L,l),R=max(R,l),ps=nw;
			nw=query(L,R);
			// printf("L=%d,R=%d,ps=%d,nw=%d\n",L,R,ps,nw);
			FL(i,L,R){
				if(ans[i]!=-1) continue;
				while(ps<nw-1&&vis[ps]) ps++;
				if(!vis[ps]) ans[i]=ps,vis[ps]=1;
				if(ps==nw-1&&vis[ps]) break;
			}
		}
		FL(i,0,n-1){
			if(ans[i]!=-1) continue;
			while(ps<n-1&&vis[ps]) ps++;
			if(!vis[ps]) ans[i]=ps,vis[ps]=1;
		}
		FL(i,0,n-1) assert(ans[i]!=-1&&ans[i]<=n-1&&ans[i]>=0);
		return ans;
	// }
}
