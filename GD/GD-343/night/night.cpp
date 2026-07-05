#include<bits/stdc++.h>
using namespace std;
const int N=255;
int c,T,n,m,a[N],b[N];
bool chk()
{
	for(int i=1;i<=n;i++)
		if(a[i]!=b[i])
			return 0;
	return 1;
}
signed main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);cout.tie(0);
    cin>>c>>T;
    while(T--)
    {
    	cin>>n>>m;
    	for(int i=1;i<=n;i++)
    		cin>>a[i];
    	for(int i=1;i<=m;i++)	
    		cin>>b[i];
    	if(m==1)
    	{
    		int s=0;
    		for(int i=1;i<=n;i++)
    			s^=a[i];
    		if(s==b[m])
    		{
    			cout<<"Yes\n";
	    		for(int i=1;i<=n-m;i++)
	    			cout<<"1 ";
	    		cout<<'\n';	
			}
    		else cout<<"No\n";
    		continue;
		}
		if(n!=m)
		{
			cout<<"No\n";	
			continue;
		}
		if(chk())
			cout<<"Yes\n";
		else cout<<"No\n";
	}
    return 0;
}
