//GZ-019 贵阳市第三实验中学 刘明远 
#include<bits/stdc++.h>
using namespace std;

int n,c,t,k;
string s;
bool check(string t)
{
	int ans=0;
	for(int i=0;i<t.size();i++)
	{
		for(int j=1;i+j-1<=t.size();j++)
		{
			string tmp=s.substr(i,j);
			if(tmp<s) ans++;
			if(ans>k) return ans;
		}
	}
	return ans;
}

int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","W",stdout);
	scanf("%d%d",&c,&t);
	while(t--)
	{
		cin>>n>>k;
		cin>>s;
		int i;
		for(i=0;i<n;i++)
		{
			if(s[i]=='1')
				break;
		}
		if(i>=n){
			cout<<"Impossible";
			continue;
		}
		int res;
		while(1)
		{
			string t;
			t="1"+s;
			res=check(t);
			if(res==k)
			{
				cout<<t;
				break;
			}
			if(res>k) break;
			t="0"+s;
			res=check(t);
			if(res==k)
			{
				cout<<t;
				break;
			}
			if(res>k) break;
			s=t;
		}
		if(res>k){
			cout<<"Impossible";
			continue;
		}
	}
}
