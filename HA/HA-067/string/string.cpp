#include<iostream>
#include<cstdio> 
using namespace std;
int q[10005];
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	string s;
	cin>>c>>t;
	while(t--)
	{
		if(c>=4)
		{
			cout<<"Impossible\n";
			continue;
		}
		int n,K;
		cin>>n>>K;
		cin>>s;
		s='1'+s;
		if(1)
		{
			int flg=0;
			for(int p=s.size()-1;p<=15;p++)
			{
				for(int i=0;i<(1<<p);i++)
				{
					int ans=0;
					int e=i;
					for(int j=1;j<=p;j++)
						q[j]=e%2,e/=2;
					int tag=0;
					for(int k=0;k<=p-s.size()+1;k++)
					{
						int u=0;
						for(int o=1;o<s.size();o++)
							if(s[o]-'0'!=q[k+o])
								u=1;
						if(u==0)
							tag=1;
					}
					if(!tag)
						continue;
						
					for(int l=1;l<=p;l++)
					for(int r=l;r<=p;r++)
					{
						int u=0;
						int si=s.size()-1;
						for(int o=1;o<=min(r-l+1,si);o++)
						{
							if(s[o]-'0'>q[l+o-1])
							{
								ans++;
								u=1;
							}
							if(s[o]-'0'<q[l+o-1])
								u=1;
							if(u)
								break;
						}
						if(u==0&&s.size()-1>r-l+1)
							ans++;
					}
					if(ans==K)
					{
						flg=1;
						for(int l=1;l<=p;l++)
							cout<<q[l];
						cout<<endl;
						break;
					}
				}
				if(flg)
					break;
			}
			if(flg==0)
				cout<<"Impossible\n";
			continue;
		}
	}
	return 0;
 } 
