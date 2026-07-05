#include<bits/stdc++.h>
#define ll long long
#define PII pair<int,int>
#include<string>
using namespace std;

template<typename T1,typename T2>
inline void MAX(T1 &a,T2 b) {a=a>b?a:b;}
template<typename T1,typename T2>
inline void MIN(T1 &a,T2 b) {a=a<b?a:b;}

int c;
int n,k; string s,ans;

bool check(string ss)
{
	bool fi=0; int num=0;
	for (int l=0;l<ss.size();l++) for (int r=l;r<ss.size();r++)
	{
		string t="";
		for (int i=l;i<=r;i++) t+=ss[i];
		if (t==s) fi=1;
		if (t<s) num++;
	}
	return (fi && num==k);
}

void dfs(int x,string ss)
{
	if (check(ss) && ss.size()<ans.size()) ans=ss;
	if (x>15) return;
	dfs(x+1,ss+'0'); dfs(x+1,ss+'1');
}

void work()
{
	ans="12312312313123123123123";
	if (c<=3)
	{
		cin>>n>>k>>s;
		dfs(1,"");
		if (ans.size()>15) cout<<"Impossible\n";
		else cout<<ans<<"\n";
	}
}

int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int t; cin>>c>>t;
	while (t--) work();

	return 0;
}

