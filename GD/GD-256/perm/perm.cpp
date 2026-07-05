#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int n,te;
void init(int c,int t){
	te=c;
	return ;
}
vector<int> perm(int n){
	vector<int>ans(n);
	if(te>=9&&te<=10){
		ans[0]=0;
		for(int i=1,p=1,now=1;i<n;i++){
			int q=query(0,i);
			if(q>now){
				ans[i]=now;
				now++;
				while(q>now){
					while(ans[p])p++;
					ans[p]=now;
					now++;
				}
			}
		}	
		return ans;
	}else if(te>=11&&te<=12){
		int i=0;
		for(;i<n-1;i++){
			int q=query(i+1,n-1);
			if(q==0)break;
			ans[i]=q;
		}
		for(int j=n-1;j>i;j--){
			int q=query(0,j-1);
			ans[j]=q;
		}
		return ans;
	}else {
		int l=-1,r=n-1;
		while(l+1<r){
			int mid=(l+r)>>1;
			int te=query(0,mid);
			if(te==0)l=mid;
			else r=mid;
		}
		int tem=r;
		l=r;
		ans[l]=-1;
		for(int i=1;i<n;i++){
			if(r-l+1!=i){
				int te=query(l,r);
				for(int k=l;i<te;i++){
					while(ans[k])k++;
					ans[k]=i;
				}
				if(i>=n)break;
			}
			int op;
			if(l==0)op=1;
			else if(r==n-1)op=0;
			else {
				int te=query(0,r);
				if(te==i)op=1;
				else op=0;
			}			
			if(!op){
				int L=0,R=l;
				while(L+1<R){
					int mid=(L+R)>>1;
					int te=query(mid,r);
					if(te==i)R=mid;
					else L=mid;
				}
				ans[L]=i;
				l=L;
			}else {
				int L=r,R=n-1;
				while(L+1<R){
					int mid=(L+R)>>1;
					int te=query(l,mid);
					if(te==i)L=mid;
					else R=mid;
				}
				ans[R]=i;
				r=R;
			}
		}
		ans[tem]=0;
//		for(int i:ans)cout<<i<<' ';
		return ans;
	}
}
/*
11 1
10
9 5 3 2 1 0 4 6 7 8
*/
