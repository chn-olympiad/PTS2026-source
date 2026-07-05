#include<bits/stdc++.h>
#include "perm.h"
using namespace std;
int cc;
void init(int c,int t) 
{
	cc=c;
    return;
}
vector<int> perm(int n) 
{
	vector<bool> vis(n,0);
	vector<int> ans(n,-1);vector<int> b;
	if(cc>=9&&cc<=12)
	{
		int cnt=0;
		if(query(0,0))
		{
			int r=1;
			for(int i=1;i<n;i++)
			{
				int xx=query(0,i);
				if(xx>r)
				{
					vis[r]=1;ans[i]=r;r=xx;//cout<<r<<endl;
				}
			}
			for(int i=0;i<n;i++)if(!vis[i])b.push_back(i);
			for(int i=0;i<n;i++)
			{
				if(ans[i]==-1)ans[i]=b[cnt++];
			}
			//for(int i=0;i<n;i++)cout<<ans[i]<<" ";
			return ans;
		}
		for(int i=n-1;i>=1;i--)
		{
			ans[i]=query(0,i-1);
			vis[ans[i]]=1;
			if(ans[i]==0)
			{
				for(int j=n-1;j>=0;j--)if(!vis[j])b.push_back(j);
				for(int j=i-1;j>=0;j--)
				{
					ans[j]=b[cnt++];
				}
				//for(int j=0;j<n;j++)cout<<ans[j]<<" ";
				return ans;
			}
		} 
		return ans;
	}
	
    int l=0,r=n-1;
    while(l<r)
    {
    	int mid=(l+r)>>1;
    	if(query(l,mid))r=mid;
    	else l=mid+1;
	}
	ans[r]=0;
	//cout<<r<<endl;
	int ss=0;
	for(int x=1;x<n;)
	{
		
		//cout<<x<<" "<<l<<" "<<r<<endl;
		//
		int la=query(l,n-1);
		//cout<<x<<" "<<l<<" "<<r<<" "<<la<<endl;
		if(la>x)
		{
			//cout<<x<<endl;
			int xl=r+1,xr=n-1;
			while(xl<xr)
			{
				int mid=(xl+xr)>>1;
				la=query(l,mid);
				if(la>x)xr=mid;
				else xl=mid+1;
			}
			//cout<<la<<endl;
			for(int i=r+1;i<xl;i++)b.push_back(i),ss++;
			r=xl;la=query(l,r);
			//cout<<xr<<endl;
			//cout<<x<<" "<<xr<<endl;
			ans[xr]=x;
			//cout<<xl<<endl;
			for(int y=x+1;y<la;y++)
			{
				ans[b[b.size()-1]]=y;ss++;
				b.pop_back();
			}	
			x=la;	
		}
		else
		{
			//cout<<x<<endl;
			int xl=0,xr=l-1;//cout<<xl<<endl;
			while(xl<xr)
			{
				//cout<<xl<<" "<<xr<<endl;
				int mid=(xl+xr+1)>>1;
				//cout<<mid<<" "<<r<<endl;
				la=query(mid,r);
				if(la>x)xl=mid;
				else xr=mid-1;
			}
			
			for(int i=xl+1;i<=l-1;i++)b.push_back(i),ss++;
			l=xl;la=query(l,r);
			ans[xl]=x;
			for(int y=x+1;y<la;y++)
			{
				//cout<<b.size()<<endl;
				ans[b[b.size()-1]]=y;ss++;
				b.pop_back();
			}
			x=la;
		}
	}
	//cout<<ss<<endl;
	//for(int i=0;i<n;i++)cout<<ans[i]<<" ";
    return ans;
}
