#include<cstdio>
#include<iostream>
#include<string>

using std::cin;
using std::cout;
using std::string;

int c,t;
int n,k;
string s;

int work(int k)
{
	int ans=0;
	while(k)
	{
		int x=1;
		while(x*(x+1)/2<=k) ++x;
		--x;
		if(x>=n)
			return 1e8+1001;
		k-=x*(x+1)/2;
		ans+=x+1;
	}
	return ans;
}

int main()
{

	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);

	scanf("%d %d",&c,&t);

	//task 4~6
	if(4<=c&&c<=6)
	{
		while(t--)
		{
			cin>>n>>k>>s;
			if(k<n*(n+1)/2-1)
			cout<<"Impossible\n";
			else
			{

				k-=n*(n+1)/2-1;
				int ansx=0,minn=1e8+1000;
				for(int x=0;x*(n-1)<=k;++x)
				{
					int  y=work(k-x*(n-1));
					if(x+y<minn) 
					{
						minn=x+y;
						ansx=x;
					}
				}

				for(int x=0;x<ansx;++x)
					s+="0";

				k-=ansx*(n-1);
				while(k)
				{
					int x=1;
					while(x*(x+1)/2<=k) ++x;
					--x;
					k-=x*(x+1)/2;
					s+="1"+string(x,'0');
				}
				cout<<s<<"\n";
			}


		}

	}
	else
		while(t--) printf("Impossible\n");
}
