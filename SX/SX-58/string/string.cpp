#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,cnt[10];
char s[210];
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k;
		cin>>s;
		for(int i=0;i<n;i++)
		{
			if(s[i]=='1') cnt[1]+=1;
			else cnt[0]+=1;
		}
		if(cnt[1]==0)
		{
			if(cnt[0]==1) {cout<<"Impossible"<<endl;continue;}
			int num,sum=0,s1=0;
			num=cnt[0];
			while(sum<k)
			{
				sum=(2*num-n+2)*(n-1)/2;
				num++;
			}
			if(sum==k)
				for(int i=1;i<=num-1;i++) cout<<"0";
			else
				cout<<"Impossible";
			cout<<endl;
			continue;
		}
		if(cnt[0]==0)
		{
			cout<<s;
			k=k-(n+2)*(n-1)/2;
			while(k>0)
			{
				cout<<"0";
				k=k-n;
			}
			cout<<endl;
			continue;
		}
	}
	return 0;
}