#include<bits/stdc++.h>
using namespace std;
#include "perm.h"
//#include "grader.cpp" 
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
    int a[30004],w0=0,ans[30004],vis[30004];
	set<int> s;
    memset(a,0,sizeof(a));
    memset(vis,0,sizeof(vis));
	a[n-1]=a[0]=n;
    for(int i=n-2;i>=0;--i){
    	a[i]=query(0,i);
    	if(a[i]==0){
    		w0=i+1;
    		break;
    	}
	}
	int lst=a[w0];
	for(int i=w0;i>0;--i){
		a[i]=query(i,n-1);
	}
	int l=w0,r=w0,midl=w0,midr=w0;
	ans[w0]=0;
	vis[w0]=1;
	for(int i=1;i<=n-1;++i){
		int lv=a[l];
		int rv=(r==w0)?lst:a[r];
		if(lv>i&&rv>i){
			//在(l,r)中
			//任意填均可
			while(midl>l&&vis[midl])midl--;
			while(midr<r&&vis[midr])midr++;
			if(!vis[midl]){
				ans[midl]=i;
				vis[midl]=1;
			}else{
				ans[midr]=i;
				vis[midr]=1;
			}
		}else if(lv>i&&rv<=i){
			//在(r,n-1]中
			//二分寻找第一个大于i的位置	
			int ll=r+1,rr=n-1;
			while(ll<rr){
				int mid=(ll+rr)/2;
				if(a[mid]>i)rr=mid;
				else ll=mid+1;
			}
			ans[rr]=i;
			vis[rr]=1;
			r=rr;
		}else{
			//在[0,l)中
			//同上
			int ll=0,rr=l-1;
			while(ll<rr){
				int mid=(ll+rr+1)/2;
				if(a[mid]>i)ll=mid;
				else rr=mid-1;
			}
			ans[ll]=i;
			vis[ll]=1;
			l=ll;
		}
	}
	vector<int> v;
	for(int i=0;i<=n-1;++i)v.push_back(ans[i]);
	return v;
}
/*
0 1
6
4 2 3 5 0 1
*/
