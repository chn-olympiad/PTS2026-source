#include <bits/stdc++.h>
using namespace std;
int c,T,n,k,f[2010];
string s,p;
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>T;
	while(T--)
	{
		cin>>n>>k>>s;
		if(1<=c && c<=3)
		{
			int flag=0;
			for(int i=n;i<=15;i++)
			{
				for(int t=0;t<(1<<i);t++)
				{
					int fl=0,m=k;
					p="";
					for(int j=0;j<i;j++) p+='0'+(t>>j&1);
					for(int l=0;l<i;l++)
					{
						for(int r=l;r<i;r++)
						{
							if(p[r]<s[r-l])
							{
								m-=i-r;
								break;
							}
							else if(p[r]>s[r-l]) break;
							else if(r-l+1<n) --m;
							else if(r-l+1==n)
							{
								fl=1;
								break;
							}
						}
					}
					if(fl && m==0)
					{
						cout<<p<<endl;
						flag=1;
						break;
					}
				}
				if(flag) break;
			}
			if(!flag) puts("Impossible");
		}
		else if(4<=c && c<=6)
		{
			k-=n*(n+1)/2-1;
			if(k<0)
			{
				puts("Impossible");
				continue;
			}
			for(int i=1;i<=k;i++) f[i]=20000;
			for(int i=1;i<n-1;i++)
			{
				int x=i*(i+1)/2;
				for(int j=0;j<k-x;j++)
				{
					f[j+x]=min(f[j+x],f[j]+i+1);
				}
			}
			int ans=20000,id=n,t=n,o=k;
			do{
				if(t+f[o]<ans) ans=t+f[o],id=t;
				o-=n-1,++t;
			}while(o>=0);
			s="";
			k-=(id-n)*(n-1);
			ans-=id;
			while(id--) s+='0';
			while(k)
			{
				for(int i=n-2;i;i--)
				{
					int x=i*(i+1)/2;
					if(k>=x && ans==f[k-x]+1+i)
					{
						s+='1';
						for(int j=1;j<=i;j++) s+='0';
						k-=x,ans-=i+1;
						break;
					}
				}
			}
			cout<<s<<endl;
		}
	}
}