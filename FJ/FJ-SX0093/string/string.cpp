#include<bits/stdc++.h>
using namespace std;
long long c,t,n,k,ff=0;
string s,l;
queue<string>q;
long long pd(string a,string b)
{
	long long sum=0,x=a.size();
	for(long long i=0;i<=x-1;i++)
	{
		for(long long j=i;j<=x-1;j++)
		{
			string c="";
			for(long long k=i;k<=j;k++)
			{
				c+=a[k];
			}
			if(c<b)sum++;
		}
	}
	return sum;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie();
	cout.tie();
	cin>>c>>t;
	if(!(7<=c&&c<=9))
	{
		
		while(t--)
		{
			ff=0;
			cin>>n>>k;
			cin>>s;
			if(pd(s,s)>k)
			{
				cout<<"Impossible"<<endl;
				continue;
			}
			while(!q.empty())q.pop();
			q.push(s);
			while(!q.empty())
			{
				string t=q.front();
				q.pop();
			//	cout<<t<<endl;
				long long o=pd(t,s);
				if(o==k)
				{
					cout<<t<<endl;
					ff=1;
					break;
				}
				if(s=="0")
				{
					cout<<"Impossible"<<endl;
					ff=1;
					break;
				}
				if(t.size()<15)
				{
					q.push('0'+t);
					q.push('1'+t);
					q.push(t+'0');
					q.push(t+'1');
				}
			}
			if(ff==0) cout<<"Impossible"<<endl;
		}
	}
	else
	{
		while(t--)
		{
			cin>>n>>k;
			cin>>s;
			if(pd(s,s)>k)
			{
				cout<<"Impossible"<<endl;
				continue;
			}
			string o="",p="";
			long long u=1;
			for(long long i=1;i<=65;i++)
			{
				if(!u)break;
				for(long long j=1;j<=65;j++)
				{
					o="";
					p="";
					for(long long k=1;k<=i;k++)o+='0';
					for(long long k=1;k<=j;k++)p+='0';
					//p+='0';
					l=o+s+p;
				//	cout<<l<<" "<<s<<" "<<pd(l,s);
				    long long o=pd(l,s);
					if(o==k)
					{
						cout<<l<<endl;
						u=0;
						break;
					}
				//
					if(o>k)break;
					
				}
			}
			if(u)
			{
				cout<<"Impossible"<<endl;
			}
		}
	}	
}
