#include "perm.h"

int id;

void init(int c, int t)
{
    id = c;
	return;
}
int a[30100];

void slove_A(int n)
{
	int q[30100],t=1,c=0;
	a[1] = 0 , q[1] = 1;
	for(int i=2;i<=n;i++)
	{
		q[i] = query(0,i-1);
		
		if(q[i] != q[i-1])
		{
			a[i] = ++c;
			while(c < q[i]-1)
			{
				if(a[++t] == -1)
					a[t] = ++c;
				else
					t++;
			}
		}
	}
	return ; 
}

int find_left(int s,int t,int to,int n)
{
	int r = s-1,l = 1,mid;
	while(l<r)
	{
		mid = ((l+r)>>1)+1;
		if(query(mid-1,t-1) > to)
			l = mid;
		else
			r = mid - 1;
	}
	return l;
}

int find_right(int s,int t,int to,int n)
{
	int r = n,l = t+1,mid;
	while(l<r)
	{
		mid = (l+r)>>1;
		if(query(s-1,mid-1) > to)
			r = mid;
		else
			l = mid + 1;
	}
	return l;
}

void slove(int n)
{
	int l,r,t,xl,xr,nex;
	xl = xr = l = r = find_right(1,1,0,n);
	a[l] = 0;
	
	t = 1;
	while(( l > 1 || r < n ) && t<n)
	{
		if(r == n || query(0,r-1) > t)
		{			
			nex = find_left(l,r,t,n);
			l = nex;
		}
		else
		{
			nex = find_right(l,r,t,n);
			r = nex;
		}
		a[nex] = t++;
		nex = query(l-1,r-1);
		while(t < nex)
		{
			while(xl-1 >= l && t < nex)
			{
				xl --;
				if(a[xl] == -1)
					a[xl] = t++;
			}
			while(xr+1 <= n && t < nex)
			{
				xr ++;
				if(a[xr] == -1)
					a[xr] = t++;
			}
		}
	}
}

std::vector<int> perm(int n)
{
	for(int i=1;i<=n;i++)
		a[i] = -1;
		
	if(id == 9 || id == 10)
		slove_A(n);
    else
    	slove(n);
    	
	std::vector<int> ans;
    	
    for(int i=1;i<=n;i++)
    	ans.push_back(a[i]);
			
	return ans;
}
