//GZ-037 毕节七星关东辰实验学校 张碧昊 
#include<bits/stdc++.h>
#include<iostream>
#include<queue>
#include<algorithm>
using namespace std;
typedef long long ll;

int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ll c,t;
	cin>>c>>t;
	for(int r=1;r<=t;r++)
	{
		ll n,k;
		ll c1=0;
		ll c2=0;
		ll s[3333];
		string h;
		cin>>n>>k;
		cin>>h;
		for(int i=1;i<=n;i++)
		{
			s[i]=h[i-1]-'0';
			if(s[i]!=1)
			c1++;
		}
		if((n*(n+1))/2>k){
			cout<<"Impossible"<<endl;
			continue;
		}
		if(c1==0)
		{
		
		ll q=n;
		while((q*(q+1))/2<k)
		{
			q++;
		}
		
		ll op=(q*(q+1)/2-k);
		for(int i=q-op;i>=1;i--)
		{
			cout<<0;
		}
		for(int i=1;i<=n;i++)
		{
			cout<<1;
			
		}
		for(int i=1;i<=op-1;i++)
		{
			cout<<0;
		}
		cout<<endl;
		}
		else
		cout<<"Impossible"<<endl;
	}
	return 0;
}

