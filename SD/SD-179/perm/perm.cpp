#include "perm.h" 
void init(int c,int t) 
{
    return;
}
std::vector<int> perm(int n) 
{
	std::vector<int> a(n);
	bool f[300005];
	memset(f,0,sizeof(f));
	int l,r;
	int L=0,R=n-1,ans=0;
	if(query(0,0)!=0) 
	{
		l=r=0;
		a[0]=0,f[0]=1;		
	}
	else
	{
		while(L<=R)
		{
			int mid=(L+R)>>1;
			if(query(0,mid)!=0)
			{
				ans=mid;
				R=mid-1;
			}
			else L=mid+1;
		}
		l=r=ans;
		a[ans]=0,f[ans]=1;	
	}
	int flag=0;
	L=0,R=l-1;
	while(L<=R)
	{
		int mid=(L+R)>>1;
		if(query(mid,l)>1)
		{
			flag=1;
			ans=mid;
			L=mid+1;
		}
		else R=mid-1;
	}
	if(flag) l=ans;
	if(!flag)
	{
		L=r+1,R=n-1;
		while(L<=R)
		{
			int mid=(L+R)>>1;
			if(query(r,mid)>1)
			{
				ans=mid;
				R=mid-1;
			}
			else L=mid+1;
		}
		r=ans;	
	}
	a[ans]=1;
	f[ans]=1;
	for(int i=2;i<=n-1;i++)
	{
		flag=0;
		if(query(l,r)>i)
		{
			for(int j=l;j<=r;j++)
			{
				if(!f[j]) 
				{
					f[j]=1,a[j]=i,flag=1;
					break;
				}
			}
		}
		if(flag) continue;
		L=0,R=l-1;
		while(L<=R)
		{
			int mid=(L+R)>>1;
			if(query(mid,r)>i)
			{
				flag=1;
				ans=mid;
				L=mid+1;
			}
			else R=mid-1;
		}	
		if(flag) a[ans]=i,f[ans]=1,l=ans;
		if(flag) continue;
		L=r+1,R=n-1;
		while(L<=R)
		{
			int mid=(L+R)>>1;
			if(query(l,mid)>i)
			{
				flag=1;
				ans=mid;
				R=mid-1;
			}
			else L=mid+1;
		}	
		a[ans]=i,f[ans]=1,r=ans;			
	}
    return a;
}
