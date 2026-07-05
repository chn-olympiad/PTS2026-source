#include<bits/stdc++.h>
using namespace std;
int n,k;
int s[210];
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int cc,tt;
	scanf("%d%d",&cc,&tt);
	while(tt--)
	{
		scanf("%d%d",&n,&k);
		char c;
		for(int i=1;i<=n;i++)
		{
			cin>>c;
			s[i]=c-'0';
		}
		if(cc==4 || cc==5 || cc==6)
		{
			if(k<n*(n+1)/2-1 || (n==1 && k>=1))
			{
				cout<<"Impossible\n";
				continue;
			}
			int kk;
			for(int i=1;1;i++)
			{
				cout<<0;
				if((i+1)*(i+2)/2-1>k)
				{
					kk=k-i*(i+1)/2-1;
					break;
				}
			}
			while(kk>0)
			{
				cout<<1;
				for(int i=1;1;i++)
				{
					cout<<0;
					if((i+1)*(i+2)/2-1>kk)
					{
						kk=kk-i*(i+1)/2-1;
						break;
					}
				}
			}
			cout<<endl;
		}
	}
	return 0;
}