#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
const int M=2005;
int a[M][M],vis[M];
vector<int> ans,d;
queue<int> k;
int C,p,N;
void init(int c, int t) {
	C=c;
	return;
}
vector<int> perm(int n) {
	N=n;
	while(!ans.empty())ans.pop_back();
	while(!k.empty())k.pop();
	for(int i=1;i<=n;i++)vis[i]=0;
	for(int i=1;i<=n;i++)ans.push_back(-1);
	if(C==1||C==2||C==3||C==4||C==5||C==6||C==7||C==8||C>=13){
		int l=1,r=n;
		while(l<r){
			int mid=(l+r)>>1;
			if(query(0,mid-1)==0)l=mid+1;
			else r=mid;
		}
		ans[l-1]=0;
		int g=query(l-1,r-1);
		for(int i=1;i<n;i++){
			if(g>i){
				int q=k.front();
				k.pop();
				ans[q-1]=i;
			}else{
				if(query(0,r-1)==i){
					int ll=r+1,rr=n;
					while(ll<rr){
						int mid=(ll+rr)>>1;
						if(query(l-1,mid-1)==i)ll=mid+1;
						else rr=mid;
					}
					ans[rr-1]=i;
					for(int j=r+1;j<rr;j++)k.push(j);
					r=rr;
					g=query(l-1,r-1);
				}else{
					int ll=1,rr=l-1;
					while(ll<rr){
						int mid=(ll+rr+1)>>1;
						if(query(mid-1,r-1)==i)rr=mid-1;
						else ll=mid;
					}
					ans[ll-1]=i;
					for(int j=ll+1;j<l;j++)k.push(j);
					l=ll;
					g=query(l-1,r-1);
				}
			}
			
		}
	}else if(C==9||C==10){
		vis[0]=1;
		ans[0]=0;
		int t=1;
		for(int i=2;i<=n;i++){
			int g=query(0,i-1);
			if(g!=t){
				vis[t]=1;
				ans[i-1]=t;
				t=g;
			}
		}t=1;
		for(int i=1;i<=n;i++)
			if(ans[i-1]==-1){
				while(vis[t])t++;
				vis[t]=1;
				ans[i-1]=t;
			}
	}else if(C==11||C==12){
		int l=1,r=n;
		while(l<r){
			int mid=(l+r)>>1;
			if(query(0,mid-1)==0)l=mid+1;
			else r=mid;
		}
		ans[l-1]=0;
		for(int i=1;i<n;i++){
			if(r==n)l--,ans[l-1]=i;
			else if(l==1)r++,ans[r-1]=i;
			else if(query((l-1)-1,r-1)==i)r++,ans[r-1]=i;
			else l--,ans[l-1]=i;
		}
	}
	return ans;
}
