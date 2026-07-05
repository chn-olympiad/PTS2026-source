#include<bits/stdc++.h>
#include "perm.h"
using namespace std;

#define ll int
#define foru(a,b,c) for(ll a=b;a<=c;a++)
#define ford(a,b,c) for(ll a=b;a>=c;a--)
#define endl "\n"

ll C,T,flld[30005];
struct prm{
	ll l,r,pos;
	bool fn;
}a[30005];

void init(int c,int t){
	C=c,T=t;
}

vector<int>perm(int n){
	foru(i,0,n-1)a[i]={0,0,0,0},flld[i]=0;
	ll l=0,r=n-1,ma=1,ln,rn;
	while(l<r){
		ll mid=(l+r)>>1;
		if(query(l,mid)>=1){
			r=mid;
		}else{
			l=mid+1;
		}
	}
	a[0]={0,0,l,1};
	flld[l]=0;
	ln=l,rn=l;
	
	while(ma<n){
		ford(i,ln-1,0){
			ll q=query(i,rn);
			if(q>ma){
//				foru(j,i+1,ln-1){
//					a[j]={i+1,ln-1,0,0};
//				}
				if(q-ma>1&&i+1<=ln-1){
					foru(j,ma+1,q-1)a[j]={i+1,ln-1,0,0};
					foru(j,q+1,n-1)a[j]={i+1,ln-1,0,0};
				}
				a[ma]={0,0,i,1};
				ma=q;
				ln=i;
				break;//
			}
		}
		foru(i,rn+1,n-1){
			ll q=query(ln,i);
			if(q>ma){
//				foru(j,rn+1,i-1){
//					a[j]={rn+1,i-1,0,0};
//				}
				if(q-ma>1&&rn+1<=i-1){
					foru(j,ma+1,q-1)a[j]={rn+1,i-1,0,0};
					foru(j,q+1,n-1)a[j]={rn+1,i-1,0,0};
				}
				a[ma]={0,0,i,1};
				ma=q;
				rn=i;
				break;//
			}
		}
	}
	
	foru(i,0,n-1){
		if(!a[i].fn){
			foru(j,a[i].l,a[i].r){
				if(!flld[j]&&flld[j]!=l){
					flld[j]=i;
					break;
				}
			}
		}else{
			flld[a[i].pos]=i;
		}
	}
	vector<ll>ans;
	foru(i,0,n-1){
		ans.push_back(flld[i]);
	}
	return ans;
}
