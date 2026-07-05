#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
void init(int c,int t){
	
}
vector<int>perm(int n){
	int l=0,r=n-1,ps0=0;
	while(l<r){
		int mid=(l+r)>>1;
		int x=query(0,mid);
		if(x)r=mid-1,ps0=mid;
		else l=mid+1;
	}
	if(!query(ps0,ps0))ps0--;
	vector<int>ans(n);
	for(int&v:ans)v=-1;
	vector<int>vis(n);
	int pr=query(0,ps0);
	ans[ps0]=0,vis[0]=1;
//	if(pr>1){
		int pre=pr,curr=ps0+1;
		for(int i=ps0+1;i<n-1;i++){
			int res=query(0,i);
			if(res!=pre){assert(!vis[pre]);
				ans[i]=pre,vis[pre]=1;
				pre=res;
			}
		}
		ans[n-1]=pre,vis[pre]=1;
		pre=query(ps0,n-1);
		for(int i=ps0-1;i>0;i--){
			int res=query(i,n-1);
			if(res!=pre){
				ans[i]=pre,vis[pre]=1;
				pre=res;
			}
		}
		ans[0]=pre,vis[pre]=1;
		int t1=0,t2=0;
		int c1=0;
		for(int i=0;i<n;i++)if(!vis[i]){
			while(c1<n&&ans[c1]!=-1)c1++;
			ans[c1]=i;
		}
//	}
	return ans;
}
/*
0 1 
100
72 29 40 61 26 75 28 98 33 60 86 95 6 20 17 54 0 63 46 65 89 49 16 32 39 74 59 7 41 1 81 91 44 8 5 12 35 80 88 36 68 73 21 10 23 4 43 92 18 38 30 19 3 96 79 25 15 22 94 85 37 13 9 55 76 82 69 14 77 84 2 53 52 51 34 71 62 56 57 27 97 70 47 87 66 31 90 58 24 45 99 48 64 11 78 67 42 83 93 50
*/
