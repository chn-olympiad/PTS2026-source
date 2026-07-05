#include<bits/stdc++.h>
using namespace std;
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);cout.tie(0);
	int c,t;
	int n,k;
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k;
		string s;
		bool flagz=0;
		cin>>s;
		for(int i=0;i<n;i++)
			if(s[i]=='1')
			{
				cout<<"Impossible"<<endl;
				flagz=1;
				break;
			}
		if(flagz) continue;
			bool flag=0,flag2=0,flag5=0;
			int ans=(n+2)*(n-1)/2,dis=n,cnt;
			cnt=n-1;
			string num1,num2;	
			int ans2,cnt1,dis2,flag3=0,flag1=0;
			while(ans<=k)
			{
				if(k-ans>cnt&&(k-ans)<2*(cnt))
				{
					flag5=1;
					ans2=ans,cnt1=cnt,dis2=dis;
					flag3=flag2,flag1=flag;
					num1=s,num2=s;
					while(ans<=k)
					{
						if(ans+cnt<=k)
						{
							flag2=0;
							num1+='0';
							ans+=cnt;
							if(dis<n-1)
							{
								cnt++,dis++;
							}
						} 
						else
						{
							if(flag2) break;
							flag2=1;  
							num1+='1';
							cnt=1;
							dis=1;
						}
						if(ans==k)
						{
							flag=1;
							break;
						}				
					}
					flag3=1;
					num2+='1';
					cnt1=1;
					dis2=1;
					while(ans2<=k)
					{
						if(ans2+cnt1<=k)
						{
							flag3=0;
							num2+='0';
							ans2+=cnt1;
							if(dis2<n-1)
							{
								cnt1++,dis2++;
							}
						} 
						else
						{
							if(flag3) break;
							flag3=1;
							num2+='1';
							cnt1=1;
							dis2=1;
						}
						if(ans2==k)
						{
							flag1=1;
							break;
						}				
					}					
				}
				if(ans==k)
				{
					flag=1;
					break;
				}			
				if(ans+cnt<=k)
				{
					flag2=0;
					s+='0';
					ans+=cnt;
					if(dis<n-1)
					{
						cnt++,dis++;
					}
				} 
				else
				{
					if(flag2) break;
					flag2=1;
					s+='1';
					cnt=1;
					dis=1;
				}

				//cout<<ans<<endl;
			}
			if(flag||flag1) 
			{
				if(flag5) 
				{
					if(num1.size()<num2.size()) cout<<num1;
					else cout<<num2;
				}
				else cout<<s;
				cout<<endl;
			}
			else cout<<"Impossible"<<endl;			

	}
	return 0;
}
