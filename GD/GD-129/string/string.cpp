#include<bits/stdc++.h>
#define ll long long
#define pb emplace_back
#define ull unsigned ll
using namespace std;
const int N=205;
int C;
int n,m;
string s;
namespace S1{
	string t,res,T;
	int sum;
	void solve()
	{
		for(int i=n;i<=16;i++)
		{
			for(int mask=0;mask<(1<<i);mask++)
			{
				t="";
				for(int j=1;j<=i;j++)
					t+=('0'+((mask>>j-1)&1));
				if(t.find(s)+1==0) continue;
				sum=0;
				for(int j=1;j<=i;j++)
				{
					T="";
					for(int k=j;k<=i;k++)
					{
						T+=t[k-1];
						if(T<s) sum++;
						else break;
					}
					if(sum>m) break;
				}
				if(sum==m)
				{
					cout<<t<<"\n";
					return;
				}
			}
		}
		cout<<"Impossible\n";
		return;
	}
}
void mian()
{
	cin>>n>>m>>s;
	if(C<=3)
	{
		S1::solve();
		return;
	}
	cout<<"Impossible\n";
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0);
	int T;
	cin>>C>>T;
	while(T--) mian();
	return 0;
}
