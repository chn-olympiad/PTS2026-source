#include<bits/stdc++.h>
#define ll long long 
#include "perm.h"
using namespace std;
const int N=51010;
int a[N],vis[N],b[N],d[N],dis[N],n;
void init(int c,int t){return;}
std::vector<int> perm(int n){
	memset(a,0x3f,sizeof(a));
	memset(vis,0,sizeof(vis));
	memset(b,0,sizeof(b));
	ll l=0,r=n-1,k=0,num=0,lx=0,rx=0,cnt=1,pos=0;
	while(l<=r){
		ll mid=(l+r)>>1;
		k=query(0,mid);
		if(k>0)r=mid-1,pos=mid;
		else l=mid+1;
	}
	lx=l,rx=l;
	a[lx]=0;
	vis[0]=1;
	while(cnt<n){
		l=rx,r=n-1;
		num=1e9;
		while(l<=r){
			ll mid=(l+r)>>1;
			k=query(lx,mid);
			if(k>cnt)r=mid-1,pos=mid,num=k;
			else l=mid+1;
		}
		if(num!=1e9){
			a[pos]=cnt,vis[cnt]=1;
			ll p=num;
			num--;
			for(int i=lx+1;i<pos;i++){
				if(a[i]<n)continue;
				while(vis[num]&&num>=0)num--;
				if(num<0)break;
				a[i]=num,vis[num]=1;
			}
			cnt=p,rx=pos;
		}else{
			l=0,r=lx;
			while(l<=r){
				ll mid=(l+r)>>1;
				k=query(mid,rx);
				if(k>cnt)l=mid+1,pos=mid,num=k;
				else r=mid-1;
			}
			if(num!=1e9){
				a[pos]=cnt,vis[cnt]=1;
				ll p=num;
				num--;
				for(int i=pos+1;i<rx;i++){
					if(a[i]<n)continue;
					while(vis[num]&&num>=0)num--;
					if(num<0)break;
					a[i]=num,vis[num]=1;
				}
				cnt=p,lx=pos;
			}
		}
	}
	vector<int>ans;
	ll tot=0;
	for(int i=0;i<n;i++)if(!vis[i])b[++tot]=i;
	for(int i=0;i<n;i++)if(a[i]>=n)a[i]=b[tot],tot--;
	for(int i=0;i<n;i++)ans.push_back(a[i]);
	return ans;
}
