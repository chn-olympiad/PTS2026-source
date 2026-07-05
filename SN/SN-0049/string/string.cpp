//SN-0049 郑好 西北工业大学附属中学 
#include<iostream>
#include<string>
using namespace std;

int c,T,n,k;
string s;

int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>T;
	while(T--)
	{
		cin>>n>>k>>s;
		if(c>=4&&c<=6)
		{
			if(k<n*(n+1)/2-1)
			{
				cout<<"Impossible"<<endl;
			}
			else if(k==n*(n+1)/2-1)
			{
				cout<<s<<endl;
			}
			else
			{
				int t=n;
				while((t+1)*(t+2)/2-1<=k)
					t++;
				bool flag=0;
				string ans;
				for(int i=t;i>=1;i--)
				{
					if(i*(i+1)/2-1<=k)
					{
						k-=i*(i+1)/2-1;
						if(flag)
							ans=ans+'1';
						flag=1;
						for(int j=1;j<=i;j++)
							ans=ans+'0';
					}
					if(!k)
						break;
				}
				if(!k)
					cout<<ans<<endl;
				else
					cout<<"Impossible"<<endl;
			}
		}
		else
		{
			cout<<"Impossible"<<endl;
		}
	}
	return 0;
}
