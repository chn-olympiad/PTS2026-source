#include<bits/stdc++.h>
#define look_time cerr<<(clock()-Time)*1.0/CLOCKS_PER_SEC<<"\n"
#define look_memory cerr<<abs(&M2-&M1)/1024.0/1024.0<<"\n"
#include "perm.h"

std::vector<int> a;
bool vis[30004];
int d[30004];

void init(int c, int t) {
    return;
}

std::vector<int> perm(int n){
	a.clear();
	a.resize(n);
	memset(vis,0,sizeof(vis));
	memset(d,-1,sizeof(d));
	int l=-1,r=-1,L=-1,R=-1,now=0;
	int ll=0,rr=n-1,res=-1;
	int lnum=-1,rnum=-1;
	while(ll<=rr){
		int mid=(ll+rr)>>1;
		int mex=query(ll,mid);
		if(mex>0){
			rr=mid-1;
			res=mid;
			d[mex]=1;
		}else{
			ll=mid+1;
			d[mex]=0;
		}
	}
	l=r=L=R=res;
	a[res]=0;
	vis[res]=1;
	while((l>0 || r<n-1) && now<n){
		int fl=-1;
		if(now+1<=lnum) fl=0;
		else if(now+1<=rnum) fl=1;
		else{
			int num=query(0,r);
			if(num>now+1){
				fl=0;
				lnum=num-1;
			}else{
				fl=1;
				rnum=num-1;
			}
		}		
		if(!fl){
			for(int i=l-1;i>=0;i--){
				int mex=query(i,r);
				if(mex>now+1){
					a[i]=now+1;
					vis[i]=1;
					l=i;
					int tmp=now+2;
					now=mex-1;
					while(tmp<=now && L-1>=l){
						L--;
						if(!vis[L]){
							vis[L]=1;
							a[L]=tmp;
							tmp++;
						}
					}
					while(tmp<=now && R+1<=r){
						R++;
						if(!vis[R]){
							vis[R]=1;
							a[R]=tmp;
							tmp++;
						}
					}
					break;
				}
			}
		}else{
			for(int j=r+1;j<n;j++){
				int mex=query(l,j);
				if(mex>now+1){
					a[j]=now+1;
					vis[j]=1;
					r=j;
					int tmp=now+2;
					now=mex-1;
					while(tmp<=now && L-1>=l){
						L--;
						if(!vis[L]){
							vis[L]=1;
							a[L]=tmp;
							tmp++;
						}
					}
					while(tmp<=now && R+1<=r){
						R++;
						if(!vis[R]){
							vis[R]=1;
							a[R]=tmp;
							tmp++;
						}
					}
					break;
				}
			}
		}
		if((l==0&&r==n-1) || now==n-1) break;
	}
    return a;
}
