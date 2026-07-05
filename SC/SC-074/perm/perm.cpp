#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
#define int long long
#define pi pair<int,int>
#define ull unsigned long long
const int N=3e4+10;
int a[N],b[N],ans[N];
bool vis[N];
int C,T;
void init(int c,int t){
	C=c,T=t;
	return;
}
int nn;
int chk0(int l,int r){
	if(l==r){
		ans[l]=0;vis[0]=true;
		return l;
	}
	int mid=(l+r)>>1;
	if(query(l-1,mid-1)==0)return chk0(mid+1,r);
	return chk0(l,mid);
}
vector<int>perm(int n){
	nn=n;
	cin>>n;
	for(int i=1;i<=n;i++)cin>>a[i];
	int l=0,r=0;
	memset(ans,-1,sizeof ans);
	memset(vis,false,sizeof vis);
	if(C==9||C==10){
		vis[0]=true;ans[1]=0;
		int pre=1,prei=2;
		for(int i=2;i<=n;i++){
			int now=query(1-1,i-1);
			if(now!=pre){
				vis[pre]=true,ans[i]=pre;pre++;
				for(int j=prei;j<i;j++){
					if(pre>=now)break;
					if(ans[j]==-1){
						ans[j]=pre;pre++;
					}
				}
				pre=now;
			}
		}
	}
	else if(C==11||C==12){
		l=chk0(1,n),r=l;
		int v0=-1,val=1;
		while(l!=1||r!=n){
			if(l==1){
				for(int i=r+1;i<=n;i++)ans[i]=val,val++;
				break;
			}
			else if(r==n){
				for(int i=l-1;i>=1;i--)ans[i]=val,val++;
				break;
			}
			else{
				v0=query(l-1-1,r-1);
				if(v0==val+1)ans[--l]=val;
				else ans[++r]=val;
				val++;
			}
		}
	}
	else{
		l=chk0(1,n),r=l;
		for(int i=1;i<n;i++){
			int L=1,R=l,ANS=-1;
			if(query(l-1,r-1)>=i+1){
				for(int j=l;j<=r;j++){
					if(ans[j]==-1){
						vis[i]=true,ans[j]=i;break;
					}
				}
				continue;
			}
			if(query(1-1,r-1)>=i+1){
				while(L<=R){
					int mid=(L+R)>>1;
					if(query(mid-1,r-1)>=i+1)ANS=mid,L=mid+1;
					else R=mid-1;
				}
				if(ANS!=-1){
					l=min(l,ANS);
					r=max(r,ANS);
					vis[i]=true;
					ans[ANS]=i;
					continue;
				}
			}
			else{
				L=r,R=n,ANS=-1;
				while(L<=R){
					int mid=(L+R)>>1;
					if(query(l-1,mid-1)>=i+1)ANS=mid,R=mid-1;
					else L=mid+1;
				}
				if(ANS!=-1){
					l=min(l,ANS);
					r=max(r,ANS);
					vis[i]=true;
					ans[ANS]=i;
					continue;
				}
			}
		}
		vector<int>UN;
		for(int i=0;i<n;i++)if(!vis[i])UN.push_back(i);
		for(int i=1;i<=n;i++){
			if(ans[i]==-1){
				ans[i]=UN.back();
				UN.pop_back();
			}
		}
	}
	vector<int>pri;
	for(int i=1;i<=n;i++)pri.push_back(ans[i]);
	return pri;
}