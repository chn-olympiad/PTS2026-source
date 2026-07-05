#include<bits/stdc++.h>
#include"perm.h"
using namespace std;
void init(int c,int t){
	return;
} 
vector<int> perm(int n){
	vector<int> a(n,-1); 
	int l=0,r=n-1,mid,minn=n+1,maxx=-1,k=1,tmp;
	while(l<=r){
		mid=l+r>>1;
		if(query(l,mid)>0){
			r=mid-1;
		}else{
			l=mid+1;
		}
	}
	a[l]=0;
	minn=maxx=l;
	while(minn!=0||maxx!=n-1){
		if(query(0,maxx)>k){
			l=0;
			r=minn-1;
			while(l<=r){
				mid=l+r>>1;
				if(query(mid,maxx)>k){
					l=mid+1;
				}else{
					r=mid-1;
				}
			}
			a[r]=k;
			tmp=query(r,maxx);
			for(int i=1,j=1;j<tmp-k;i++,j++){
				if(a[r+i]==-1){
					a[r+i]=k+j; 
				}else{
					j--;
				}
			}
			k=tmp;
			minn=min(minn,r);
			maxx=max(maxx,r);
		}else{
			l=maxx+1;
			r=n-1;
			while(l<=r){
				mid=l+r>>1;
				if(query(minn,mid)>k){
					r=mid-1;
				}else{
					l=mid+1;
				}
			}
			a[l]=k;
			tmp=query(minn,l);
			for(int i=1,j=1;j<tmp-k;i++,j++){
				if(a[l-i]==-1){
					a[l-i]=k+j; 
				}else{
					j--;
				}
			}
			k=tmp;
			minn=min(minn,l);
			maxx=max(maxx,l);
		}
		for(auto i:a){
			cerr<<i<<' ';
		}
		cerr<<'\n';
	}
	return a;
}
/*
T1这么简单？ 

1.二分0
2.二分1
3.二分query(p0,p1)
没二分到的随便排 
4.二分query(p query(p0,p1),p1)
没二分到的随便排 
……
O(nlogn) 

init有什么用吗（
 
11:16 过大样例辣！ 

为什么要o(n)询问啊 ！

7 1 5 2 4 6 3 0

6 4 2 0 1 3 5 7

还有1h30min 

不写了，大概60~70pts 
*/
