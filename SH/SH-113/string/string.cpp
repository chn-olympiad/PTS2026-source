#include<bits/stdc++.h>
#define ll long long
using namespace std;

const int N=5003,Mod=998244353;
string s;
int n;
bool f[16][70004];
int check(string t)
{
	int len=t.size();
	int cnt=0;
	for(int i=0;i<len;i++)
		for(int j=i;j<len;j++)
		{
			int flag=1;
			for(int k=0;k<n&&i+k<=j;k++)
				if(s[k]<t[i+k])
				{
					flag=0;
					break;
				}
				else if(s[k]>t[i+k])
				{
					flag=2;
					break;
				}
			if(flag==2||(flag==1&&j-i+1<n))
				cnt++;
		}
	return cnt;
}
int turn(string t)
{
	int b=1,len=t.size();
	int ans=0;
	for(int i=0;i<t.size();i++)
	{
		ans+=b*(t[i]-'0');
		b=(b<<1);
	}
	return ans;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(false);
	int c,T,k;
	string t;
	cin>>c>>T;
	while(T--)
	{
		cin>>n>>k;
		cin>>s;
		if(c<=3)
		{
			queue<string> q;
			q.push(s);
			bool flag=0;
			memset(f,0,sizeof(f));
			while(!q.empty())
			{
				string tp=q.front();
				q.pop();
				int len=tp.size();
				if(f[len][turn(tp)]) continue;
	//			cout<<tp<<endl;
				int chq=check(tp);
				if(chq==k)
				{
					cout<<tp<<'\n';
					flag=1;
					break;
				}
				if(len>15)break;
				if(chq<k)
				{
					q.push('0'+tp);
					q.push('1'+tp);
					q.push(tp+'0');
					q.push(tp+'1');
				}
				f[len][turn(tp)]=1;
			}
			if(!flag)
				cout<<"Impossible\n";
		}
		else
			cout<<"Impossible\n";
	}
	return 0;
}
