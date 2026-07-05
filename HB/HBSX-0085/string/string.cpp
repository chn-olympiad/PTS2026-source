#include<bits/stdc++.h>
#define int long long
using namespace std;
int n,k,c,T;
int s[50],t[50],nums,numt,now;
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	cin>>c>>T;
	while(T--)
	{
		int flag=0;
		nums=0,numt=0;
		cin>>n>>k;
		for(int i=1;i<=n;i++)
		{
			cin>>s[i];
			nums+=s[i];
			nums*=10;
	    }
		for(int i=1;i<=(1<<15);i++)
		{		
			int cnt=0,now=0,numt=0;
			memset(t,-1,sizeof(t));
			int q=i;
			while(q!=0)
			{
				t[++cnt]=(q%2);
				q=q/2;
			}
			for(int l=1;l<=15;l++)
			{
				for(int r=l;r<=15;r++)
				{
					for(int k=l;k<=r;k++)
					{
						numt+=t[k];
						numt*=10;
					}
					if(numt<nums)
					{
						now++;
					}
					if(now==k)
					{
						flag=1;
						for(int z=l;z<=r;z++)
						{
							cout<<t[z];
						}
						break;
					}
					if(flag==1)
					{
						break;
					}
				}
				if(flag==1)
				{
					break;
				}
			}
			if(flag==1)
			{
				break;
			}
		}
		if(flag==0)
		{
			cout<<"Impossible";
		}	
		cout<<"\n";
	}
	return 0;
}
//i believe i can't master the char or string at all :(
