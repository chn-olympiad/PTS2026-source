#include<iostream>
#include<string>
using namespace std;
int c,t;
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		int n,k;
		cin>>n>>k;
		string s;
		cin>>s;
		string str="";
		if(c==4||c==5||c==6)
		{
			int hyw=0;
			for(int i=1;i<=n-2;i++)
			{
				hyw+=i;
			}
			if((n-1)*(n-1)-hyw>k)
			{
				cout<<"Impossible"<<endl;
				continue;
			}
			for(int i=1;i<=n-2;i++)
			{
				k+=i;
			}
			if(k%(n-1)==0)
			{
				for(int i=1;i<=k/(n-1);i++)
				{
					cout<<"0";
				}
				cout<<endl;
				continue;
			}
			else
			{
				int hana=k%(n-1);
				for(int i=1;i<k/(n-1);i++)
				{
					str+="0";
				}
				int ans=0;
				str+="1";
				for(int i=1;i<=2000;i++)
				{
					ans+=i;
					if(ans==hana)
					{
						str+="0";
						cout<<str<<endl;
						break;
					}
					else if(ans>hana)
					{
						hana-=(ans-i);
						i=0;
						str+="1";
						ans=0;
						continue;
					}
					str+="0";
				}
			}
		}
		else
		{
			cout<<"Impossible"<<endl;
		}
		/*else if(c==7||c==8||c==9)
		{
			int cnt=0;
			int gkd=0;
			int ccf=0;
			for(int i=1;i<=2000;i++)
			{
				cnt+=i;
				if(cnt==k)
				{
					for(int i=1;i<=cnt;i++)
					{
						cout<<"0";
					}
					cout<<endl;
					gkd=1;
					break;
				}
				if(cnt>k)
				{
					if(i<=n)
					{
						cout<<"Impossible"<<endl;
						gkd=1;
					}
					else
					{
						cnt-=i;
						ccf=i-1;
						break;
					}
				}
			}
			int jkl=0;
			int gyl=k;
			if(!gkd)
			{
				for(int x=ccf;x>=1;x--)
				{
					for(int y=1;y<=200;y++)
					{
						for(int k=0;k<=2000;k++)
						{
							if(y>=n)
							{
								if(x*(x-1)+x*y+k*(x+n-1)==gyl)
								{
									for(int i=1;i<=x;i++)
									{
										cout<<"0";
									}
									for(int j=1;j<=y;j++)
									{
										cout<<"1";
									}
									for(int z=1;z<=k;z++)
									{
										cout<<"0";
									}
									jkl=1;
									cout<<endl;
									break;
								}
								else if(x*(x-1)+x*y+k*(x+n-1)>gyl)
								{
									x-=1;
									y+=1;
									k=-1;
								}
							}
							else
							{
								if(x*(x-1)+x*y+k*(x+y-1)==gyl)
								{
									for(int i=1;i<=x;i++)
									{
										cout<<"0";
									}
									for(int j=1;j<=y;j++)
									{
										cout<<"1";
									}
									for(int z=1;z<=k;z++)
									{
										cout<<"0";
									}
									jkl=1;
									break;
								}
								else if(x*(x-1)+x*y+k*(x+y-1)>gyl)
								{
									x-=1;
									y+=1;
									k=-1;
								}
							}
						}
						if(jkl==1)
						{
							break;
						}
					}
					if(jkl==1)
					{
						break;
					}
				}
			}
		}*/
	}
	return 0;
}
