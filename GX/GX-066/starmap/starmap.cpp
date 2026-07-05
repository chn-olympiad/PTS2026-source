
#include "starmap.h"
#include<bits/stdc++.h>
using namespace std;

void init(int c, int t) {
    return;
}
void starmap(int n, int m, int k, int p, std::vector<int> u,
 vector<int> v) {

	
		int u1,v1;
		int js,flag=0;
		int b[1005];
		
		memset(b,0,sizeof(b));
		js=0;
		for(int i=1;i<=m;i++)
		{
			
			cin>>u1>>v1;
			b[u1]+=1;
			b[v1]+=1;
			if(b[u1]==n-1)
			{
				js+=1;
			}
			if(b[v1]==n-1)
			{
				js+=1;
			}
		}
		//sort(b+1,b+n+1);
		/*for(int i=1;i<=n;i++)
		{
			cout<<b[i]<<" ";
		}*/
		while(js<n)
		{
			sort(b+1,b+n+1);
			for(int i=1;i<=k;i++)
			{
				b[i]+=k-1;
				if(b[i]>=n-1&&b[i]-k+1<n-1)
				{
					js+=1;
				}
			}
		}
		flag=(n-1)%2;
		int sp=0,sum=0;
		sort(b+1,b+n+1);
		
		for(int i=1;i<=n;i++)
		{
			//cout<<b[i]%(n-1)<<" ";
			//sum1+=b[i]%(n-1);
			//cout<<sum1<<" ";
			if(b[i]%2==flag)
			{
				sp+=b[i]-n+1;
			}
			else
			{
				sum+=1;
			}
		}
		//c/out<<((sp%4)+sum)/2<<" ";
		report(n*n/2-n/2-((sp%4)+sum)/2);
		int pi=n*n/2-n/2-((sp%4)+sum)/2;
		for(int i=1;i<=pi;i++)
		{
			invert(std::vector<int>{1, 3});
		}
}
