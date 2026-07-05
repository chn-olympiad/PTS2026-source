#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
void init(int c, int t) {
    return;
}
int tong[30005];
struct o{
	int wz,x;
}a[30005];
bool cmp(o x,o y){
	return x.x<y.x;
}
vector<int> perm(int n) {
    vector<int>ans;
    for(int i=1;i<=n;i++)ans.push_back(-1);
	memset(tong,0,sizeof tong);
	int hh=-1,l=-1,len=0;
	for(int i=1;i<n;i++){
		int pp=query(i,n-1);
		if(pp!=hh)hh=pp,tong[pp]=1,a[++len]={i-1,pp},ans[i-1]=pp;
		if(pp==0){
			l=i-1;
			break;
		}
	}
	if(l==-1)l=n-1;
	hh=-1;
	for(int i=n-2;i>=l;i--){
		int pp=query(0,i);
		if(pp!=hh)hh=pp,tong[pp]=1,a[++len]={i+1,pp},ans[i+1]=pp;
	}
	sort(a+1,a+1+len,cmp);
	int ll=l,rr=l,xb=0;
	while(tong[xb]&&xb<n)xb++;
	for(int i=2;i<=len;i++){
		if(a[i].wz<ll){
			for(int j=a[i].wz+1;j<ll;j++){
				ans[j]=xb;
				xb++;
				while(tong[xb]&&xb<n)xb++;
			}
			ll=a[i].wz;
		}else{
			for(int j=rr+1;j<a[i].wz;j++){
				ans[j]=xb;
				xb++;
				while(tong[xb]&&xb<n)xb++;
			}
			rr=a[i].wz;
		}
	}
    return ans;
}
