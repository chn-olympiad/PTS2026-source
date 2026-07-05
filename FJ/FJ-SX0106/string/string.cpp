#include<bits/stdc++.h>
using namespace std;
const int N=2e2+11;
char z[N];
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int id,T,n,k,dan,x;
	cin>>id>>T;
	while(T--)
	{
		scanf("%d%d",&n,&k);
		cin>>z+1;
		if(4<=id && id<=6)
		{
			for(int i=1; i<n; i++)
				k=k-i;
			k-=(n-1);
			if(k<0 || k%(n-1)!=0)
				printf("Impossible");
			else
				for(int i=1; i<=n+k/(n-1); i++)
					printf("0");
			printf("\n");
		}
		else if(10<=id && id<=12)
		{
			x=n+1;
			for(int i=1; i<=n; i++)
				if(z[i]=='1')
				{
					x=i;
					break;
				}
			if(x==n+1)
			{
				for(int i=1; i<n; i++)
					k=k-i;
				k-=(n-1);
				if(k<0 || k%(n-1)!=0)
					printf("Impossible");
				else
					for(int i=1; i<=n+k/(n-1); i++)
						printf("0");
				printf("\n");
			}
			else
			{
				x=x-1;
				k=k-(x+1)*x/2;
				// cout<<k<<endl;
				if(k<0)
					printf("Impossible");
				for(int i=0; ; i++)
				{
					if(k==0)
					{
						for(int j=1; j<=i; j++)
							printf("0");
						for(int j=1; j<=n; j++)
							cout<<z[j];
						break;
					}
					k=k-(n+i);
					if(k<0)
					{
						printf("Impossible");
						break;
					}
				}
				printf("\n");
			}
		}
		else
			printf("Impossible\n");
	}
}
/*

10:07++
10:20--
11:43++

*/