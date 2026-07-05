#include<bits/stdc++.h>
#include<queue>
#include "perm.h"
#define ll long long
#define endl "\n"
#define pb push_back
using namespace std;
//bool bg;
const ll N=1e6+5;
ll n,m,C,T;
ll an[N];
std::vector<int> ans;
//bool ed;
void init(int c,int t){
	C=c,T=t;
}
namespace sub2{
	ll bo[N];
	queue<ll> q;
	void sovle(ll n){
		ll l=0,r=n-1,aans=n-1;
		while(l<=r){
//			cerr<<l<<' '<<r<<endl;
			ll mid=(l+r)>>1;
			if(query(l,mid)>0) r=mid-1,aans=mid;
			else l=mid+1;
		}
		l=r=aans;
//		cout<<aans<<endl;
		for(int i=1;i<=n;i++) an[i]=-1,bo[i]=0;
		while(!q.empty()) q.pop();
		an[aans]=0,bo[0]=1;
		for(int i=1;i<n;i++){
			if(bo[i])continue;
//			cerr<<i<<'\n';
			if(query(l,n-1)>i){
				for(int j=r+1;j<n;j++){
					ll su=query(l,j);
					if(su>i){
						an[j]=i,bo[i]=1;
						for(int k=r+1;k<j;k++) q.push(k);
						for(int k=i+1;k<su;k++){
							an[q.front()]=k,q.pop();
							bo[k]=1;
						}
						r=j;
						break;
					}
				}
			}
			else{
				for(int j=l-1;j>=0;j--){
					ll su=query(j,r);
					if(su>i){
						an[j]=i,bo[i]=1;
						for(int k=j+1;k<l;k++) q.push(k);
						for(int k=i+1;k<su;k++){
							an[q.front()]=k,q.pop();
							bo[k]=1;
						}
						l=j;
						break;
					}
				}
			}
		}
//		cerr<<"!\n";
		ans.clear();
		for(int i=0;i<n;i++) ans.pb(an[i]);
//		for(int i:ans) cout<<i<<' ';
	}
}
namespace subA{
	ll f[N],bo[N];
	void sovle(ll n){
		for(int i=0;i<n;i++) f[i]=query(0,i);
		ll k=1;
		for(int i=0;i<n;i++) an[i]=0;
		ll la=0,xb=1;
		for(int i=0;i<n;i++){
			if(f[i]!=k){
				an[i]=k;
				for(int j=k+1;j<=f[i]-1;j++){
					while(an[xb]) xb++;
					an[xb]=j;
				}
				la=i,k=f[i];
			}
		} 
		ans.clear();
		for(int i=0;i<n;i++) ans.pb(an[i]);
//		return ans;
	}
}
std::vector<int> perm(int n) {
	if(C>=9&&C<=10){
		subA::sovle(n);
    	return ans;
	}
	sub2::sovle(n);
//		cerr<<"?\n";
	return ans;
}


