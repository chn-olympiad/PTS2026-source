#include "perm.h"
#include<iostream>
#define ll long long
#define ull unsigned long long
#define cll const ll
#define ci const int
#define rep(i,a,b) for(int i=a;i<=b;++i)
#define Rep(i,a,b) for(int i=b;i>=a;--i)
#define Set(a,b) memset(a,b,sizeof(a))
#define Cpy(a,b) memcpy(a,b,sizeof(b))
#define all(x) x.begin(),x.end()
using namespace std;
int CC,P0;
void init(int c,int t){
	CC=c;
	return;
}
vector<int> perm(int n){
	vector<int> res(n,-1);
	int L=0,R=0,lst=1;
	if(CC!=9&&CC!=10){
		int l=0,r=n-1;
		while(l<=r){
			int mid=(l+r)/2; lst=query(0,mid);
			if(lst>0)r=mid-1,L=R=mid;
			else l=mid+1;
		}
		res[L]=0; lst=1;
	} else res[0]=0;
	int kss,lp=n; P0=L;
	if(CC==11||CC==12){
		if(P0>=n/2){
			vector<bool> ok(n,0); ok[0]=1;
			rep(j,P0+1,n-1) ok[res[j]=query(0,j-1)]=1;
			rep(j,0,n-1)if(!ok[j])res[--L]=j;
			return res;
		}
		else{
			vector<bool> ok(n,0); ok[0]=1;
			Rep(j,0,P0-1) ok[res[j]=query(j+1,n-1)]=1;
			rep(j,0,n-1)if(!ok[j])res[++R]=j;
			return res;
		}
	}
	vector<int> rest(0);
	rep(j,1,n-1){
		if(lst>j){
			int x=rest.back(); rest.pop_back();
			res[x]=j; continue;
		}
		bool ok=0;
		if(CC==13||CC==14){
			if(P0<=n/2){
				if(R+1<=n-1&&(lp==L?kss:kss=query(L,n-1))>j){
					lp=L; int ans=R;
					Rep(J,0,15){
						int r=ans+(1<<J);
						if(r<=n-1&&query(L,r)<=j)ans=r;
					} ans++, lst=query(L,ans);
					rep(k,R+1,ans-1)rest.push_back(k); res[ans]=j,R=ans;
				}
				else{
					int ans=L;
					Rep(J,0,15){
						int l=ans-(1<<J);
						if(l>=0&&query(l,R)<=j)ans=l;
					}ans--, lst=query(ans,R);
					rep(k,ans+1,L-1)rest.push_back(k); res[ans]=j,L=ans;
				}
			}else{
				if(L>=1&&(lp==R?kss:kss=query(0,R))>j){
					lp=R;
					int ans=L;
					Rep(J,0,15){
						int l=ans-(1<<J);
						if(l>=0&&query(l,R)<=j)ans=l;
					}ans--, lst=query(ans,R);
					rep(k,ans+1,L-1)rest.push_back(k); res[ans]=j,L=ans;
				}
				else{
					int ans=R;
					Rep(J,0,15){
						int r=ans+(1<<J);
						if(r<=n-1&&query(L,r)<=j)ans=r;
					} ans++, lst=query(L,ans);
					rep(k,R+1,ans-1)rest.push_back(k); res[ans]=j,R=ans;
				}
			}
			continue;
		}
		if(P0<=n/2){
			if(CC==9||CC==10){
				rep(i,R+1,n-1){
					lst=query(L,i);
					if(lst>j){rep(k,R+1,i-1)rest.push_back(k); res[i]=j,R=i,ok=1; break;}
				}
				continue;
			}
			if(R+1<=n-1&&(lp==L?kss:kss=query(L,n-1))>j){
				lp=L;
				rep(i,R+1,n-1){
					lst=(i==n-1?kss:query(L,i));
					if(lst>j){rep(k,R+1,i-1)rest.push_back(k); res[i]=j,R=i,ok=1; break;}
				}
			}
			else Rep(i,0,L-1){
				lst=query(i,R);
				if(lst>j){rep(k,i+1,L-1)rest.push_back(k); res[i]=j,L=i,ok=1; break;}
			}
		}else{
			if(L>=1&&(lp==R?kss:kss=query(0,R))>j){
				lp=R;
				Rep(i,0,L-1){
					lst=(i==0?kss:query(i,R));
					if(lst>j){rep(k,i+1,L-1)rest.push_back(k); res[i]=j,L=i,ok=1; break;}
				}
			}
			else rep(i,R+1,n-1){
				lst=query(L,i);
				if(lst>j){rep(k,R+1,i-1)rest.push_back(k); res[i]=j,R=i,ok=1; break;}
			}
		}
	}
	return res;
}
