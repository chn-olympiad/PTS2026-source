#include "perm.h"
#include<queue>
#include<iostream>
#include<cstdio> 
#include<map>
#define ll long long
using namespace std;
void init(int c, int t) {
    return;
}
struct xds{
	ll l,r,z;
}yd1[200005],yd2[200005];
void js(xds yd[],ll b,ll l,ll r,ll n){
	yd[b]={l,r,n};
	if(l==r)return;
	ll mid=(l+r)>>1;
	js(yd,b<<1,l,mid,n);
	js(yd,b<<1|1,mid+1,r,n);
}
void gc(xds yd[],ll b,ll x,ll y,ll z){
	if(yd[b].l>=x&&yd[b].r<=y){
		yd[b].z=min(yd[b].z,z);
		return;
	}
	if(x<=yd[b<<1].r)gc(yd,b<<1,x,y,z);
	if(y>yd[b<<1].r)gc(yd,b<<1|1,x,y,z);
}
ll cd(xds yd[],ll b,ll x){
	if(yd[b].l==yd[b].r){
		return yd[b].z;
	}
	if(x<=yd[b<<1].r)return min(yd[b].z,cd(yd,b<<1,x));
	else return min(yd[b].z,cd(yd,b<<1|1,x));
}
queue<ll>kw;
ll zhi1[50005],zhi2[50005];
ll a[50005];
std::vector<int> perm(int n) {
    int l=1,r=n;
    for(ll i=1;i<=n;i++){
    	zhi1[i]=zhi2[i]=-1;
	}
    js(yd1,1,1,n,n),js(yd2,1,1,n,n);
    ll wz=n;
    ll cnt=0;
	ll lz,rz;
    while(l<=r){
    	cnt++;
    	int mid=(l+r)>>1;
    	ll dz=query(0,mid-1);
    	zhi1[mid]=dz;
    	gc(yd1,1,1,dz,mid);
    	if(dz>=1){
    		wz=mid;
    		rz=dz;
    		r=mid-1;
		}
		else{
			l=mid+1;
		}
	}
	ll dl=wz,dr=wz;
	lz=query(wz-1,n-1);
	a[wz]=1;
	for(ll i=2;i<=n;i++){
		if(i<=rz&&i<=lz){
			ll jw=kw.front();
			kw.pop();
			a[jw]=i;
			continue;
		}
		if(i<=rz){
			ll dw=n-cd(yd2,1,i)+1;
			l=dw,r=dl-1,wz=dw;
			while(l<=r){
				cnt++;
				ll mid=(l+r)>>1;
				ll dz=zhi2[mid];
				if(dz==-1){
					zhi2[mid]=dz=query(mid-1,n-1);
				}
				gc(yd2,1,1,dz,n-mid+1);
				if(dz>=i){
					wz=mid;
					lz=dz;
					l=mid+1;
				}
				else r=mid-1;
			}
				
			a[wz]=i;
			for(ll j=wz+1;j<dl;j++){
				kw.push(j);
			}
			dl=wz;
		}
		else{
			ll dw=cd(yd1,1,i);
			l=dr+1,r=dw,wz=dw;
			while(l<=r){
				cnt++;
				ll mid=(l+r)>>1;
				ll dz=zhi1[mid];
				if(dz==-1){
					dz=zhi1[mid]=query(0,mid-1);
				}
				gc(yd1,1,1,dz,mid);
				if(dz>=i){
					wz=mid;
					rz=dz;
					r=mid-1;
				}
				else l=mid+1;
			}
			a[wz]=i;
			
			for(ll j=dr+1;j<wz;j++){
				kw.push(j);
			}
			dr=wz;
		}
	}
	std::vector<int>re;
	re.clear();
	for(ll i=1;i<=n;i++){
		re.push_back(a[i]-1);
	}
	return re;
} 
/*
wo ai qian zao ai yin

anon tianxiaowudi


80~90 + 0 + 0 =80~90 
si le

shui zhi dao zai last 10min xiang chu zhen jie de tong
*/
