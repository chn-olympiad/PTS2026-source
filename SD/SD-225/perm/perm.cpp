#include<bits/stdc++.h> 
#include "perm.h"
using namespace std;
void init(int c, int t) {
    return;
}
vector<int> perm(int n) {
    vector <int> ans(n);
    for(int i=1;i<=n;i++) ans.push_back(0);
    int wei=0,l=0,r=n-1,cnt=0,shang=0;
	while(l<=r){
		int mid=(l+r)/2;
		if(query(l,mid)){
			wei=mid;
			r=mid-1;
		}
		else l=mid+1;
	}
	if(wei==0){
		cnt=shang=1;
		for(int i=1;i<n;i++){
			int p=query(0,i);
			if(p!=shang){
				ans[i]=cnt++;
				for(int j=1;j<=i;j++)
					if(ans[i]==0) ans[i]=cnt++;
			}
			shang=p;
		}
		return ans;
	}
	l=wei,r=wei,shang=1;
	while(l!=0||r!=n-1){
		int xian;
		if(l!=0){
			xian=query(l-1,r);
			if(xian!=shang){
				ans[l-1]=shang;
				--l;
				continue;
			}
		}
		ans[++r]=shang;
		++shang;
	}
    return ans;
}
