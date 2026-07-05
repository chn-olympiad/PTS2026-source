#include<bits/stdc++.h>
#include "perm.h"
# define Maxn 30005
using namespace std;
bool vis[Maxn],vis1[Maxn];
int C,q[Maxn];
int L,R;
void init(int c,int t) {C=c;return ;}
vector<int> ans;
int Ask[Maxn];
int tr[Maxn];
void update(int x,int n,int v) {
	x++;
	for(int i=x;i<=n;i+=(i)&(-i))
	tr[i]+=v;
}
int tr_query(int x) {
	int res=0;x++;
	for(int i=x;i;i-=(i)&(-i))
	res+=tr[i];
	return res;
}
std::vector<int> perm(int n) {
	L=R=-1,ans.clear();
	for(int i=0;i<n;i++) update(i,n,1);
	for(int i=n-2;i>=0;i--) {
		Ask[i]=query(0,i);
		if(Ask[i]==0) {
			q[i+1]=0;
			L=R=i+1;
			vis[i+1]=1;
			update(0,n,-1);
			break;
		}
	}
	if(L==-1) {
		q[0]=0;
		L=R=0;
		vis[0]=1;
		update(0,n,-1);
	}
	int lstx=n+1;
	for(int i=0;i<L;i++) {
		int x=query(i+1,n-1);
		if(x<lstx) q[i]=x,update(x,n,-1),vis[i]=1;
		lstx=x;
	}
	lstx=n+1;
	for(int i=n-1;i>L;i--) {
		int x=Ask[i-1];
		if(x<lstx) q[i]=x,update(x,n,-1),vis[i]=1;
		lstx=x;
	}
	int limit=0;
	for(int i=0;i<L;i++) {
		if(!vis[i]) {
			int l=limit,r=n-1,mid,j=-1;
			while(l<=r) {
				mid=(l+r)>>1;
				if(tr_query(mid)-tr_query(limit)) j=mid,r=mid-1;
				else l=mid+1;
			}
//			printf("%d\n",j);
			q[i]=j,update(j,n,-1);
		}
		else limit=q[i];
	}
	limit=0;
	for(int i=n-1;i>L;i--) {
		if(!vis[i]) {
			int l=limit,r=n-1,mid,j=-1;
			while(l<=r) {
				mid=(l+r)>>1;
				if(tr_query(mid)-tr_query(limit)) j=mid,r=mid-1;
				else l=mid+1;
			}
			q[i]=j,update(j,n,-1);
		}
		else limit=q[i];
	}
	for(int i=0;i<n;i++) vis[i]=0,ans.push_back(q[i]);
	return ans;
}
