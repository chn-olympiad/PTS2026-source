#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int c,t,n,vis[30005],l,r,x,y;
int ans[30005];
int pos,cnt;
struct stu{
	int l,r,id;
}a[30005];
bool cmp(stu a,stu b){
	if(a.l==b.l){
		return a.r<b.r;
	}
	return a.l<b.l;
}
void init(int c, int t) {
    return;
}
std::vector<int> perm(int n) {
	std::vector<int> s;
    for(int i=0;i<n;i++){
    	vis[i]=0;
    	ans[i]=-1;
	}
	cnt=0;
	x=query(1,n-1),y=query(0,n-2);
	vis[x]=1;
    vis[y]=1;
    ans[0]=x,ans[n-1]=y;
    if(x==0){
    	l=0,r=0;
	}
	else if(y==0){
		l=n-1,r=n-1;
	}
	if(!vis[0]){
		for(int i=1;i<=n-2;i++){
			if(query(i,i)!=0){
				l=i,r=i;
				break;
			}
		}
	}
	ans[l]=0;
	for(int i=1;i<n;i++){
		if(vis[i]){
			if(ans[0]==i){
				l=0;
			}
			else{
				r=n-1;
			}
			continue;
		}
		x=query(0,r),y=query(l,n-1);
		if(x!=i&&y!=i){
			cnt++;
			a[cnt].l=l+1,a[cnt].r=r-1;
			a[cnt].id=i;
		}
		else if(x==i){
			int L=r,R=n-1;
			while(L<=R){
				int mid=(L+R)>>1;
				int t=query(0,mid);
				if(t!=i){
					R=mid-1;
				}
				else{
					L=mid+1;
					pos=mid;
				}
			}
			ans[pos+1]=i;
			if(pos+1<l){
				l=pos+1;
			}
			else{
				r=pos+1;
			}
		}
		else{
			int L=0,R=l;
			while(L<=R){
				int mid=(L+R)>>1;
				int t=query(mid,n-1);
				if(t!=i){
					L=mid+1;
				}
				else{
					R=mid-1;
					pos=mid;
				}
			}
			ans[pos-1]=i;
			if(pos-1<l){
				l=pos-1;
			}
			else{
				r=pos-1;
			}
		}
		vis[i]=1;
	}
	sort(a+1,a+1+cnt,cmp);
	for(int i=1,j=a[1].l;i<=cnt;i++){
		while(ans[j]!=-1){
			j++;
		} 
		ans[j]=a[i].id;
		j=max(j,a[i+1].l);
	}
	for(int i=0;i<n;i++){
		s.push_back(ans[i]);
	}
	return s;
}
