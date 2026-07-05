#include<cstdio>
#include<algorithm>
#include<iostream>
#include<vector>
#include<string>
#include<queue>
using namespace std;
long long n,k;
string s;
bool check(string t)
{
	if(t.find(s)==string::npos) return 0;
	long long cnt=0;
	for(long long len=1;len<=t.size();len++)
		for(long long j=0;j+len-1<t.size();j++)
		{
			auto tmp=t.substr(j,len);
			if(tmp<s) cnt++;
			if(cnt>k) return 0;
		}
	return cnt==k;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	long long c,T;
	cin>>c>>T;
	while(T--)
	{
		cin>>n>>k>>s;
		if(n<=15)
		{
			queue<string>q;
			q.push("");
			string ans="Impossible";
			while(!q.empty())
			{
				auto from=q.front();
				q.pop();
				if(check(from))
				{
					ans=from;
					break;
				}
				if(from.size()>=15) continue;
				q.push(from+"0");
				q.push(from+"1");
			}
			cout<<ans<<'\n';
		}
		else cout<<"Impossible\n";
	}
}