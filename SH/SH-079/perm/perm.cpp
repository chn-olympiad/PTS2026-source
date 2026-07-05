#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
int C,pos[30005];
void init(int c, int t) {
	C=c;
    return;
}
vector<int> perm(int n) {
	vector<int> ans(n,-1);
	memset(pos,0,sizeof(pos));
	int mn,mx,l=0,r=n-1;
	while(l<r){
		int mid=(l+r)/2;
		if(query(l,mid)>0)r=mid;
		else l=mid+1;
	}
	pos[0]=mn=mx=l;ans[l]=0;
    for(int i=1;i<n;){
		if(mn==0&&mx==n-1){
			for(int j=i,k=0;j<n;j++){
				while(ans[k]!=-1)k++;
				ans[k]=j;
			}
			break;
		}
		else if(mn==0)l=mx+1,r=n-1;
		else if(mx==n-1)l=0,r=mn-1;
		else if(query(0,mx)==i)l=mx+1,r=n-1;
		else l=0,r=mn-1;
		if(l==0){
			while(l<r){
				int mid=(l+r+1)/2;
				if(query(mid,mx)==i)r=mid-1;
				else l=mid;
			}
			mn=l;
		}
		else{
			while(l<r){
				int mid=(l+r)/2;
				if(query(mn,mid)==i)l=mid+1;
				else r=mid;
			}
			mx=r;
		}
		pos[i]=l;ans[l]=i;
		int t=query(mn,mx);
		for(int j=i+1,k=mn;j<t;j++){
			while(ans[k]!=-1)k++;
			ans[k]=j;
		}
		i=t;
	}
	return ans;
}
