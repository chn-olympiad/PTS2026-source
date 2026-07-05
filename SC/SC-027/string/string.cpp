#include<bits/stdc++.h>
using namespace std;
const int N=1e5+5,inf=1e9;
int n,k,a[N],b[N],val[N],f[N];
char s[N];
bool check(int len)
{
	int f1=0,f2=0;
	for(int i=1;i<=len;i++)
	{
		int j;
		for(j=0;j<n&&i+j-1<len;j++) if(a[j+1]!=b[i+j]) break;
		if(j==n) f1=1,f2+=n-1;
		else if(i+j-1==len||a[j+1]<b[i+j]) f2+=j;
		else f2+=len-i+1; 
	}
	return f1&&(f2==k); 
}
bool get(int len)
{
	for(int i=0;i<(1<<len);i++)
	{
		for(int j=1;j<=len;j++) b[j]=((i>>(j-1))&1);
		if(check(len))
		{	
			for(int j=1;j<=len;j++) printf("%d",b[j]);
			puts("");
			return 1;
		}
	}
	return 0;
}
void sol1()
{
	for(int i=n;i<=15;i++)
	{
		int fl=get(i);if(fl) {return ;}
	} 
	puts("Impossible");
}
int S(int x){return x*(x+1)/2;}
void sol2()
{
	for(int i=1;i<=k;i++) f[i]=inf;
	for(int i=1;val[i-1]<=k;i++)
	{
		val[i]=(i<n?S(i):(S(i)-S(i-n+1)));
		for(int j=0;j+val[i]<=k;j++) f[j+val[i]]=min(f[j+val[i]],f[j]+(i+1)); 
	}
	if(f[k]==inf||k<(S(n)-1)) puts("Impossible");
	else
	{
		int pos=k;
		while(pos)
		{
			for(int i=1;val[i]<=pos;i++)
			{
				if(f[pos]==f[pos-val[i]]+(i+1))
				{
					pos-=val[i];
					for(int j=1;j<=i;j++) printf("0");
					if(pos) printf("1");
				}  
			}
		}
		puts("");
	}
}
int rd()
{
	int f=1;char c;
	while(!isdigit(c=getchar())) if(c=='-') f=-1;
	int x=(c^48);
	while(isdigit(c=getchar())) x=x*10+(c^48);
	return x*f;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	for(int c=rd(),t=rd();t--;)
	{
		n=rd(),k=rd();
		scanf("%s",s+1);
		for(int i=1;i<=n;i++) a[i]=s[i]-'0';
		if(c>=1&&c<=3){sol1();continue;}
		else if(c>=4&&c<=6){sol2();continue;}
		sol1();
	}
	return 0;
}