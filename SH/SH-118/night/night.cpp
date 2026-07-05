#include<bits/stdc++.h>
#define int long long
#define N 255
using namespace std;
int c,T,n,m,a[N],b[N],A[N];
void solve1()
{
	bool found=false;
	for(int i=0;i<(1<<(n-m))&&!found;i++)
	{
		int l=3*n+1,r=n*4;
		for(int j=1;j<=n;j++)
		    A[j+3*n]=a[j];
		for(int j=0;j<n-m;j++)
		{
			int opt=(i>>j)&1;
			if(opt==0)
			{
				A[++r]=A[l]^A[l+1];
				l+=2;
			}
			else
			{
				A[--l]=A[r]^A[r-1];
				r-=2;
			}
		}
		bool flag=true;
		for(int j=1;j<=m&&flag;j++)
		{
			if(A[j+l-1]!=b[j])
			    flag=false;
		}
		if(flag)
		{
			found=true;
			cout<<"Yes"<<endl;
			for(int j=0;j<n-m;j++)
			{
				int opt=(i>>j)&1;
				cout<<opt+1<<" ";
			}
			cout<<endl;
		}
	}
	if(!found)
	    cout<<"No"<<endl;
}
signed main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    freopen("night.in","r",stdin);
    freopen("night.out","w",stdout);
    cin>>c>>T;
    while(T--)
    {
		cin>>n>>m;
		for(int i=1;i<=n;i++)
		    cin>>a[i];
		for(int i=1;i<=m;i++)
		    cin>>b[i];
		if(c<=2)
		    solve1();
		else
		    solve1();
	}
    return 0;
}
