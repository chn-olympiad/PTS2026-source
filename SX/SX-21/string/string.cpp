#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,t,n,k;
string s,ss;
signed main()
{
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k>>s;
		ss=s;
		k-=(n+1)*n/2;
		k++;
		if(k<0||s=="0")
		{
			cout<<"Impossible\n";
			continue;
		}
		else if(k==0)
		{
			cout<<s<<endl;
			continue;
		}
		else
		{
			if(c>=1&&c<=3)
			{
				k--;
				k+=(n+1)*n/2;
				bool flag=0;
				for(int i=pow(2,n+1);i<=pow(2,15);i++)
				{
					string tt=to_string(i);
					int nn=tt.size(),ans=0;
					bool f=0;
					for(int j=0;j<nn;j++)
					{
    					int jj=0;
						for(int z=j;z<nn;z++)
						{
							if(tt[z]==s[j])	jj++;
							else	break;
						}
						if(jj==n-1)	f=1;
						if(f)	break;
					}
					if(f==0)	continue;
					for(int l=0;l<nn;l++)
					{
						for(int r=l;r<nn;r++)
						{
							string sss="";
							for(int j=l;j<=r;j++)	sss+=tt[j];
							if(sss<s)	ans++;
						}
					}
					if(ans==k)	flag=1;
					if(flag==1)
					{
						ss=tt;
						break;
					}
				}
				if(flag)	cout<<ss<<endl;
				else	cout<<"Impossible\n";
			}
			if(c>=4&&c<=6)
			{
				if(k%(n-1)==0)
				{
					for(int i=1;i<=k/(n-1);i++)	cout<<"0";
					cout<<s<<endl;
				}
				else	cout<<"Impossible\n";
			}
			if(c>=7&&c<=9)
			{
				if(k%n==0)
				{
					for(int i=1;i<=k/n;i++)	cout<<"0";
					cout<<s<<endl;
				}
				else	cout<<"Impossible\n";
			}
		}
	}
	return 0;
}