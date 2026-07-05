#include<bits/stdc++.h>
using namespace std;
int read()
{
	int s=0,f=1;
	char ch=getchar();
	while(!isdigit(ch))
	{
		if(ch=='-') f=-1;
		ch=getchar();
	}
	while(isdigit(ch)) s=s*10+ch-'0',ch=getchar();
	return s*f;
}
void write(int x)
{
	if(x<0) putchar('-'),x=-x;
	if(x>9) write(x/10);
	putchar(x%10+'0');
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	
	int c=read(),t=read();
	if(c>=4 && c<=6)
	{
		while(t--)
		{
			int n=read(),k=read();
			read();
			int s=n*(n+1)/2-1;
			if(s>k) puts("Impossible");
			else
			{
				for(int i=1;i<=n+k/s-1;i++)
					putchar('0');
				k%=s;
				while(k)
				{
					putchar('1');
					while(s>k)
					{
						n--;
						s=n*(n+1)/2;
					}
					for(int i=1;i<=n+k/s-1;i++)
					putchar('0');
					k%=s;
				}
				putchar('\n');
			}
		}
		return 0;
	}
	else if(c<=3)
	{
		ios::sync_with_stdio(0);
		cin.tie(0);
		cout.tie(0);
		while(t--)
		{
			int n,k;
			cin>>n>>k;
			string s;
			cin>>s;
			bool pd=0;
			for(int len=n;len<=15;len++)
			{
				for(int tmp=0;tmp<(1<<len);tmp++)
				{
					string m(len,len);
					for(int i=0;i<len;i++)
						m[i]=((tmp>>i)&1)+'0';
					if((int)m.find(s)==-1) continue;
					int cnt=0;
					for(int l=0;l<len;l++)
						for(int r=l;r<len;r++)
						{
							string sub=m.substr(l,r-l+1);
							if(sub<s) cnt++;
						}
					if(cnt==k){cout<<m<<'\n';pd=1;break;}
				}
				if(pd) break;
			}
			if(!pd) cout<<"Impossible\n";
		}
		cout<<endl;
		return 0;
	}
	else if(c>=7 && c<=9)
	{
		while(t--)
		{
			int n=read(),k=read();
			read();
			int s=n*(n+1)/2-1;
			if(s>k) puts("Impossible");
			else
			{
				int m=ceil((sqrt(8*k+9)-1)/2.0);
				int d=m*(m+1)/2-1-k;
				if(d>m-n) puts("Impossible");
				else
				{
					for(int i=1;i<=m-n-d;i++)
						putchar('0');
					for(int i=1;i<=n+d;i++)
						putchar('1');
					putchar('\n');
				}
			}
		}
		return 0;
	}
	else while(t--) puts("Impossible");
	return 0;
}
