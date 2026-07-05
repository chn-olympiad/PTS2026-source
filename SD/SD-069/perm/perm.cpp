#include"perm.h"
#include<cstring>
#include<map>
#include<queue>
#define N 30010
#define PII pair<int,int>
using namespace std;
int a[N],now,f[N],ql[N],qr[N],qf[N],qk[N],tot=-1;
void init(int c,int t){
	
}
map<int,map<int,int> >mp;
inline int ask(int l,int r){
	if(mp[l][r]==0){
		mp[l][r]=query(l-1,r-1)+1;
	}
	return mp[l][r];
}
inline PII lfind(int l,int r,int k,int rr){
	int tk=-1;
	while(l<r){
		int mid=(l+r+1)/2,tt=ask(mid,rr);
		if(tt<=k){
			r=mid-1;
		}
		else{
			tk=tt;
			l=mid;
		}
	}
	return {l,tk};
}
inline PII rfind(int l,int r,int k,int ll){
	int tk=-1;
	while(l<r){
		int mid=(l+r)/2,tt=ask(ll,mid);
		if(tt<=k){
			l=mid+1;
		}
		else{
			tk=tt;
			r=mid;
		}
	}
	return {r,tk};
}
vector<int> perm(int n){
	mp.clear();
	tot=-1;
	for(int i=1;i<=n;++i){
		a[i]=-1;
	}
	int l=rfind(1,n,1,1).first,r=l;
	a[l]=1;now=2;
	while(now<=n){
		PII tt=lfind(0,l-1,now,r);
		if(tt.first==0){
			tt=rfind(r+1,n+1,now,l);
			if(tt.first==n+1){
				++now;
				continue;
			}
			a[tt.first]=now;++now;
			r=tt.first;
			ql[++tot]=now;qr[tot]=tt.second-1;
			qf[tot]=-1;
			qk[tot]=r;
		}
		else{
			a[tt.first]=now;++now;
			l=tt.first;
			ql[++tot]=now;qr[tot]=tt.second-1;
			qf[tot]=1;
			qk[tot]=l;
		}
		now=max(now,tt.second);
	}
	for(int j=0;j<=tot;++j){
		int l=ql[j],r=qr[j],k=qk[j],f=qf[j];
		for(int i=k;l<=r&&i>=1&&i<=n;i+=f){
			if(a[i]==-1){
				a[i]=l;
				++l;
			}
		}
	}
	vector<int>vec(n);
	for(int i=1;i<=n;++i){
		vec[i-1]=a[i]-1;
	}
	return vec;
}
/*  +1!!!
0 1
6
4 2 3 5 0 1

2435601

2####01
*/
