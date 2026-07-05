#include<bits/stdc++.h>
#define int long long//long long long long long long long long long long
using namespace std;
int csd,q,n,k;
string s,t;
void solve()
{
	cin>>n>>k>>s;
	if(csd<=3)
	{
		for(int ii=1;ii<=15;ii++)
		{
			for(int i=0;i<(1<<ii);i++)
			{
				t="";
				int x=i;
				for(int j=ii-1;j>=0;j--)
				{
					if((1<<j)&i) t=t+"1";
					else t=t+"0";
				}
				if(t.size()<s.size()) continue;
				bool ff=false;
				for(int i=0;i<=t.size()-s.size();i++)
				{
//					if(t=="0101") cout<<"               A   "<<t.substr(i,s.size())<<endl;
					if(t.substr(i,s.size())==s)
					{
						ff=true;
						break;
					}
				}
				if(!ff) continue;
//				if(t=="0101") cout<<"               A"<<1<<endl;
				string tt="";
				int sum=0;
				for(int i=0;i<t.size();i++)
				{
					tt="";
					for(int j=i;j<t.size();j++)
					{
						tt+=t[j];
						if(tt<s) sum++;
					}
				}
				if(sum==k)
				{
					cout<<t<<"\n";
//					for(int i=0;i<t.size();i++)
//					{
//						tt="";
//						for(int j=i;j<t.size();j++)
//						{
//							tt+=t[j];
////							if(tt<s) cout<<"   "<<i<<" "<<tt<<"\n";
//						}
//					}
					return;
				}
			}
		}
	}
	cout<<"Impossible\n";
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>csd>>q;
	while(q--) solve();
	return 0;
}
