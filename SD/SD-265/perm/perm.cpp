#include "perm.h"
#define rep(i,a,b) for(int i=(a);i<=(b);i++)
typedef long long ll;
const int N=3e4+9;
void init(int c, int t) {
    return;
}
ll a[N];
std::vector<int> perm(int n) {
	rep(i,0,n){
		a[i]=0;
	}
	std::vector<int> d;
	ll l=0,r=n-1;
	while(l<r){
		ll mid = (l+r)>>1;
		if(query(l,mid)==0){
			l = mid+1;
		}
		else r = mid;
	} 
	a[l] = 0;//’“µΩ0µƒŒª÷√ 
	ll lqr=l,rql=l,qs=1;
	while(qs<=n-1){
		ll k = query(lqr,rql)+1-qs;
		ll cnt=lqr;
		while(k){
			while(a[cnt]!=0){
				cnt++;
			}k--;
			a[cnt] = qs+k;
		}
		if(query(lqr,n-1)>qs){
			ll jl=rql+1,jr=n-1;
			while(jl<jr){
				ll mid = (jl+jr)>>1;
				if(query(lqr,mid)==qs){
					jl = mid+1;
				}
				else jr = mid;
			}
			rql = jl;
			a[rql] = qs;qs++;
		}
		else{
			ll jl=0,jr=lqr-1;
			while(jl<jr){
				ll mid = (jl+jr)>>1;
				if(query(mid,rql)==qs){
					jr = mid-1;
				}
				else jl = mid;
			}
			lqr = jl;
			a[lqr] = qs;qs++;
		}
	}
	rep(i,0,n-1){
		d.push_back(a[i]);
	}
    return d;
}
