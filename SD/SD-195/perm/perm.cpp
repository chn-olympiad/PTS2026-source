#include "perm.h"
#include<bits/stdc++.h>
#define pb push_back
using namespace std;
int ca;
void init(int c,int t){
    ca=c;
}
map<pair<int,int> ,int> mp;
inline int ask(int l,int r){
	if(mp[{l,r}]){
		return (mp[{l,r}]==-1?0:mp[{l,r}]);
	}
	int t;
	t=mp[{l,r}]=query(l,r);
	if(mp[{l,r}]==0)mp[{l,r}]--;
	return t;
}
int p[114514];
int t[114514];
inline vector<int> solve1(int n){
	for(int i=0;i<n;i++)p[i]=i;
	do{
		bool flag=true;
		for(int i=0;i<n&&flag;i++){
			for(int j=i;j<n&&flag;j++){
				int mex=0;
				for(int k=0;k<=n;k++)t[k]=0;
				for(int k=i;k<=j;k++)t[p[k]]++;
				while(t[mex])mex++;
				if(ask(i,j)!=mex)flag=false;
			}
		}
		if(flag)break;
	}while(next_permutation(p,p+n));
	vector<int> ans;
	for(int i=0;i<n;i++)ans.pb(p[i]);
	return ans;
}
bool vis[114514];
inline vector<int> solve2(int n){
	for(int i=0;i<n;i++)p[i]=vis[i]=0;
	p[0]=0;
	vis[0]=true;
	if(ask(0,1)==2)p[1]=1,vis[1]=true;
	for(int i=2;i<n;i++){
		if(ask(0,i)!=ask(0,i-1)){
			p[i]=ask(0,i-1);
			vis[ask(0,i-1)]=true;
		}
	}
	for(int i=1,j=1;i<n;i++){
		while(vis[j])j++;
		if(p[i]==0)vis[j]=true,p[i]=j;
	}
	vector<int> ans;
	for(int i=0;i<n;i++)ans.pb(p[i]);
	return ans;
}
inline vector<int> solve3(int n){
	for(int i=0;i<n;i++)p[i]=vis[i]=0;
	int l=0,r=n-1,ans=0;
	while(l<=r){
		int m=(l+r)>>1;
		if(ask(0,m)==0)l=m+1;
		else{
			ans=m;
			r=m-1;
		}
	}
	int c=ans;
	p[ans]=0;
	for(int l=c,r=c,cnt=0;l!=0||r!=n-1;){
		if(l==0)p[++r]=++cnt;
		else if(r==n-1)p[--l]=++cnt;
		else{
			if(ask(l-1,r)==cnt+1)p[++r]=++cnt;
			else p[--l]=++cnt;
		}
	}
	vector<int> ans2;
	for(int i=0;i<n;i++)ans2.pb(p[i]);
	return ans2;
}
inline vector<int> solve4(int n){
	for(int i=0;i<n;i++)p[i]=vis[i]=0;
	int l=0,r=n-1,ans=0;
	while(l<=r){
		int m=(l+r)>>1;
		if(ask(0,m)==0)l=m+1;
		else{
			ans=m;
			r=m-1;
		}
	}
	p[l]=0;
	vis[0]=true;
	int c=l;
	for(int l=c,r=c,cnt=0;l!=0||r!=n-1;){
		int ans=0;
		if(l!=0){
			int l2=0,r2=l-1; 
			while(l2<=r2){
				int m=(l2+r2)>>1;
				if(ask(m,r)==cnt+1)r2=m-1;
				else{
					ans=m;
					l2=m+1;
				}
			}
			if(ans!=0)l=ans;
		}
		if(ans==0){
			int l2=r+1,r2=n-1;
			while(l2<=r2){
				int m=(l2+r2)>>1;
				if(ask(l2,m)==cnt+1)r2=m-1;
				else{
					ans=m;
					l2=m+1;
				}
			}
			if(ans!=0)r=ans;
		}
		if(ans==0&&r<n-1)++r;
		else if(ans==0)--l;
		cnt=ask(l,r);
	}
	for(int i=1,j=1;i<n;i++){
		while(vis[j])j++;
		if(p[i]==0)vis[j]=true,p[i]=j;
	}
	vector<int> ansq;
	for(int i=0;i<n;i++)ansq.pb(p[i]);
	return ansq;
}
vector<int> perm(int n){
	mp.clear();
    if(ca==1||ca==2||ca==3)return solve1(n);
    else if(ca==9||ca==10)return solve2(n);
    else if(ca==11||ca==12)return solve3(n);
    else if(ca==13||ca==14)return solve4(n);
    else return solve4(n);
}
