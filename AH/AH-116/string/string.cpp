#include<bits/stdc++.h>
using namespace std;
int n,k;
int x[305];
int main()
{
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k;
		getchat();
		for(int i=1;i<=n;i++)
		{
			char op=getchar();
			x[i]=op-'0';
		}
		if(k-(n-1)*n/2+1<=0)
		{
			cout<<"Impossible"<<endl;
			continue;
		}
		
	}
	return 0;
}
