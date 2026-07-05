#include<bits/stdc++.h>
using namespace std;
const int N=2005;
int zl,T,n,k,sum;
string c;
int s[N],t[N],len[N];
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>zl>>T;
	while(T--)
	{
		cin>>n>>k>>c;
		for(int i=1;i<=n;i++) s[i]=c[i-1]-'0';
		if(zl>=1&&zl<=3)
		{
			int fl=0,ll=0;
			for(int len=n;len<=15;len++)
			{
				for(int ss=0;ss<(1<<len);ss++)
				{
					for(int i=1;i<=15;i++) t[i]=0;
					for(int i=0;i<len;i++)
					{
						if((ss>>i)&1) t[i+1]=1;
						else t[i+1]=0; 
					}
					bool ok=0;
					for(int i=1;i<=len-n+1;i++)
					{
						bool flag=0;
						for(int j=i;j<=i+n-1;j++)
						{
							if(t[j]!=s[j-i+1])
							{
								flag=1;
								break;
							}
						}
						if(!flag)
						{
							ok=1;
							break;
						}
					}
					if(!ok) continue;
					int sum=0;
					for(int i=1;i<=len;i++)
					{
						for(int j=i;j<=len;j++)
						{
							string str="";
							for(int l=i;l<=j;l++) 
								str+=char(t[l]+'0');
							if(str<c) sum++;
						}
					}
					if(sum==k) 
					{
						fl=ss,ll=len;
						break;
					}
				}
				if(fl) break;
			}
			if(!fl) cout<<"Impossible\n";
			else 
			{
				string str="";
				for(int i=0;i<ll;i++)
				{
					if((fl>>i)&1) str+='1';
					else str+='0';
				}
				cout<<str<<endl;
			}
		}
		else if(zl>=4&&zl<=6||zl==0)
		{
			if(n*(n+1)/2-1>k) cout<<"Impossible\n";
			else if(n*(n+1)/2-1==k) cout<<c<<endl;
			else
			{
				sum=0;
				for(int i=1;i<=n-2;i++) sum+=i;
				int x=(k-sum)/(n-1);
				if(x*(n-1)+sum==k)
				{
					for(int i=1;i<=x+n-2;i++) cout<<0;
					cout<<endl;
				}
				else
				{
					for(int i=1;i<=x+n-2;i++) cout<<0;
					int cha=k-sum-x*(n-1);
					cout<<1;
					int x1=(sqrt(1+8*cha)-1)/2;
					for(int i=1;i<=x1;i++) cout<<0;
					cout<<1;
					cout<<0;
				}
			}
		}
	}
	return 0;
}

