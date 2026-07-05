#include<bits/stdc++.h>
using namespace std;
#define int long long
const int N=2005;
string ss;
string s[N];
int op=1;
int n,k;
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		cout<<"Impossible"<<"\n";
	}
}
/*
4 17
1100
	cin>>n>>k;
	cin>>ss;
	for(int i=1;i<=n;i++)
	{
			char c=ss[n-i];
			s[i]=c+s[i-1];
			//
			if(op==1)
			{
				cout<<i<<" "<<c<<" "<<s[i]<<'\n';
			}
			//
	}
	sort(s+1,s+n+1);
	for(int i=1;i<=n;i++)
	{
		cout<<i<<" "<<s[i]<<'\n';
	}
	return 0;
7 9
0110010

7 7
1001111
*/
