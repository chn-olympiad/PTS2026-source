//SN-0041 王子鸣 西北工业大学附属中学 
#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,ad[5000],mini,f;
string s;
int sum1(int x)
{
	return (1+x)*x/2;
}
int sum2(int x)
{
	return (n-1)*x-sum1(n-2);
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	for(int o=1;o<=t;o++)
	{
		f=0;
		int m;
		cin>>n>>k;
		cin>>s;
		if(c!=-1) 
		{
			if(((n-1)*n-(n-1)*(n-2)/2)>k) cout<<"Impossible"<<endl;
			else
			{
				for(int i=n;i<=20000;i++)
				{
					if(sum2(i)>k)
					{
						m=i-1;
						break;
					}
					if(sum2(i)==k)
					{
						for(int j=1;j<=i;j++)
						cout<<"0";
						cout<<endl;
						f=1;
						break;
					}
				}
				if(f==0)
				{
					int y=k-sum2(m);
					for(int i=0;i<=n-1;i++)
					{
						y=k-sum2(m-i);
						for(int j=n-i;j>=1;j--)
						{
							ad[i]=0-i;
							if(sum1(j)<=y) 
							{
								y-=sum1(j);
								ad[i]+=(j+1);
							}
							if(y==1) ad[i]+=2;
							if(y==0) break;
						}
					}
					int mi=9999;
					for(int i=0;i<=n-1;i++)
					{
						if(ad[i]<mi&&ad[i]>0)
						{
						 mi=ad[i];
						 mini=i;	
						}
					}
					for(int i=1;i<=m-mini;i++)
					cout<<"0";
					y=k-sum2(m-mini);
					for(int i=n-1;i>=1;i--)
					{
						if(sum1(i)<=y)
						{
							y-=sum1(i);
							cout<<1;
							for(int j=1;j<=i;j++)	
								cout<<0;
						}

					}	if(y==1) cout<<"10";
						cout<<endl;
				}

			}
		}
	}
	return 0;
}
