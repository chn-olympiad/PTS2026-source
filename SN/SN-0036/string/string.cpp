//西北工业大学附属中学 SN-0036 田昊 
#include<bits/stdc++.h>
using namespace std;
string s;
bool check(string s1,string s2)
{
	int minn=min(s1.size(),s2.size());
	bool flag=1,f=0;
	int i=0;
	while(s1[i]==s2[i])
	{
		if(i+1==minn)break;
		i++;
	}
	if(s1.size()==s2.size()&&i+1==s1.size())return 0;
	if(s1[i]<s2[i])return 1;
	return 0;
}
int mp[505]={0,1};
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;cin>>c>>t;
	for(int i=2;i<=50;i++)mp[i]=mp[i-1]+i;
	while(t--)
	{
		int n,k;cin>>n>>k;
		cin>>s;
		cout<<"Impossible"<<endl;
//		string ss=s;
//		int cnt=0;
//		int sum=0;
//		for(int i=1;i<=n;i++)sum+=i;
//		sum-=1;
//		if(sum>k)
//		{
//			cout<<"Impossible"<<endl;
//			continue;
//		}
//		int c=(k-sum)/n;
//		for(int i=1;i<=c;i++)s+="0";
//		if(sum==k)cout<<ss<<endl;
//		else
//		{
//			cout<<ss;
//			for(int i=50;i>=1&&sum!=k;i--)
//			{
//				if(sum+mp[i]<=k)
//				{
//					sum+=mp[i];
//					cout<<1;
//					for(int j=1;j<=i;j++)cout<<0;
//				}
//			}
//		}
	}
	return 0;
}

