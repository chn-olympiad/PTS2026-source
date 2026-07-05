#include <bits/stdc++.h>

#define int long long

using namespace std;

int n,c,k,t;
string s;

string trans(int x,int l)
{
	string res="";
	for(int i=0;i<l;i++) res+=char('0'+((x>>i)&1));
	return res; 
}
void solve()
{
	cin>>n>>k>>s;
	if(c<=3)
	{
		int ans=-1;
		string res;
		for(int l=s.size();l<=15;l++)
		{
			for(int i=0;i<(1<<l);i++)
			{
				string t=trans(i,l);
				//cout<<t<<"\n";
				if(t.find(s)<t.size())
				{
					int cnt=0;
					for(int j=0;j<t.size();j++)
					{
						string now="";
						for(int rr=j;rr<t.size();rr++)
						{
							now+=t[rr];
							if(now<s) cnt++;
						 } 
					}
				//	cout<<cnt<<"\n";
					if(cnt==k) 
					{
						ans=l;
						res=t;
						break;
					}
				} 
			}
			if(ans!=-1) break;
		}
		if(ans!=-1) cout<<res;
		else cout<<"Impossible";
		cout<<"\n"; 
	}
}

signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--) solve(); 
 } 
/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100

*/ 
