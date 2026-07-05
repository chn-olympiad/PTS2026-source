#include "perm.h"
#include<bits/stdc++.h>
using namespace std;
const int N=3e4+5;
int C,T,ans[N],wz[N],a[N];
void init(int c, int t) {
    C=c,T=t;
	return;
}
std::vector<int> perm(int n) {
//	freopen("perm.out","w",stdout);
	memset(ans,-1,sizeof ans),memset(wz,-1,sizeof wz);
	int L=0,R=n-1;
	if(C==9||C==10) wz[0]=ans[0]=L=R=0;
	else 
	{
		while(L<=R)
		{
			int mid=(L+R)>>1;
			if(query(1,mid)>0) R=mid-1,wz[0]=mid;
			else L=mid+1;
		}
		ans[wz[0]]=0,L=R=wz[0],a[0]=0;	
	}
	if(C==11||C==12)
	{
		int i;
		for(i=1;i<n;i++)
		{
			if(query(L,R+1)>i) ans[++R]=i;
			else ans[--L]=i;
			if(R==n-1||L==0) break;
		}
		while(R<n-1) ans[++R]=++i;
		while(L>0) ans[--L]=++i;
	}
	else
	{
		for(int i=1;i<n;i++)
	    {
	    	int l=0,r=L-1,u;
	    	while(l<=r)
	    	{
	    		int mid=(l+r)>>1,v=query(mid,R);
	//    		cout<<"v:"<<mid<<' '<<R<<' '<<v<<endl;
	    		if(v>i) l=mid+1,wz[i]=mid,u=v;
	    		else r=mid-1;
			}
			if(wz[i]!=-1) 
			{
				ans[wz[i]]=i;
				for(int j=wz[i]+1;j<L;j++) a[++a[0]]=j;
				L=wz[i];
				while(u>i+1)
				{
					i++;
					wz[i]=a[a[0]--],ans[wz[i]]=i;
				}	
			}
			else
			{
				int l=R+1,r=n-1,u;
		    	while(l<=r)
		    	{
		    		int mid=(l+r)>>1,v=query(L,mid);
		    		if(v>i) r=mid-1,wz[i]=mid,u=v;
		    		else l=mid+1;
				}
				ans[wz[i]]=i;
				for(int j=R+1;j<wz[i];j++) a[++a[0]]=j;
				R=wz[i];
				while(u>i+1)
				{
					i++;
					wz[i]=a[a[0]--],ans[wz[i]]=i;
				}
			}
		}	
	}
	vector<int> zans;for(int i=0;i<n;i++) zans.push_back(ans[i]);
	return zans;
}
