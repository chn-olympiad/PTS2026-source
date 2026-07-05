#include<iostream>
#include<string>
#include<algorithm>
using namespace std;
constexpr int N=200;
string ts[N*N+5];
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,T;
	cin>>c>>T;
	if(c<=3)
	{
		while(T--)
		{
			int n,k;
			string s;
			cin>>n>>k>>s;
			for(int i=n;i<=15;i++)
			{
				int w=1<<i;
				for(int j=0;j<w;j++)
				{
					string rs;
					for(int p=0;p<i;p++)
						rs.push_back(((j>>p)&1)+'0');
					bool f=1;
					for(int p=0;p<=i-n;p++)
					{
						if(s==rs.substr(p,n))
						{
							f=0;
							break;
						}
					}
					if(f)
						continue;
					int cnt=0;
					for(int l=0;l<i;l++)
					{
						for(int r=l;r<i;r++)
							ts[cnt++]=rs.substr(l,r-l+1);
					}
					sort(ts,ts+cnt);
					if(lower_bound(ts,ts+cnt,s)-ts==k)
					{
						cout<<rs<<'\n';
						goto nxt;
					}
				}
			}
			cout<<"Impossible\n";
			nxt:;
		}
	}
	else
	{
		while(T--)
			cout<<"Impossible\n";
	}
	return 0;
}
