#include <bits/stdc++.h>
using namespace std;
string s;
int ch[205],len;
bool chk1(int len1)
{
	for(int i=0;i<=len1-len;i++)
	{
		for(int j=0;j<len;j++)
		{
			if(s[j]-'0'!=ch[i+j]) break;
			else if(j==len-1) return true;
		}
	}
	return false;
}
bool chk2(int len1,int k)
{
	int cnt=0;
	for(int i=0;i<len1;i++)
	{
		string now;
		for(int j=0;j<len1-i;j++)
		{
			now+=(ch[i+j]+'0');
			if(now<s) cnt++;
		}
	}
	if(cnt==k) return true;
	return false;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		int n,k;
		cin>>n>>k;
		cin>>s;
		len=s.size();
		bool flag=0;
		for(int len1=1;len1<=15;len1++)
		{
			for(int i=0;i<(1<<len1);i++)
			{
				for(int j=0;j<len1;j++)
				{
					if(i&(1<<j)) ch[j]=1;
					else ch[j]=0;
				}
				if(chk1(len1)&&chk2(len1,k))
				{
					
					for(int i=0;i<len1;i++) cout<<ch[i];
					cout<<'\n';
					flag=1;
					break;
				}
			}
			if(flag) break;
		}
		if(!flag) cout<<"Impossible\n";
	}
	return 0;
}