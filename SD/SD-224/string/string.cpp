#include<bits/stdc++.h>
#define int long long
using namespace std;
int read()
{
	int x=0,f=1;
	char ch=getchar();
	while(ch<'0'||ch>'9')
	{
		if(ch=='-')f=-1;
		ch=getchar();
	}
	while(ch>='0'&&ch<='9')
	{
		x=x*10+ch-'0';
		ch=getchar();
	}
	return x*f;
}
const int N=255;
char ch[N];
int C,T,a[N],n,k,p[N],m[N],flag;
void dfs(int x,int nw)
{
	if(flag==1)return;
	if(x==0)
	{
//		cout<<nw<<'\n';
		for(int j=0;j<=nw-n;j++)
		{
			for(int i=1;i<=j;i++)m[i]=p[i];
			for(int i=j+1;i<=j+n;i++)m[i]=a[i-j];
			for(int i=j+n+1;i<=nw;i++)m[i]=p[i-n];
			//cout<<i-nw+n<<" "<<i<<" "<<nw<<" "<<a[i-nw+n]<<' ';
			int res=0;
			for(int i=1;i<=nw;i++)
			{
				for(int j=i;j<=nw;j++)
				{
					for(int k=i;k<=j;k++)
					{
						if(k-i+1>n)break;
						if(m[k]<a[k-i+1])
						{
							res++;
							break;
						}
						if(m[k]>a[k-i+1])break;
						if(k==j&&j-i+1<n)res++;
					}
				}
			}
			if(res==k)
			{
				for(int i=1;i<=nw;i++)cout<<m[i];cout<<'\n';
				flag=1;
				return;
			}
		}
		
		return;
	}
	dfs(x-1,nw);
	p[x]=1;
	dfs(x-1,nw);p[x]=0;
}
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	C=read();T=read();
	while(T--)
	{
		n=read();k=read();
		cin>>ch;
		for(int i=1;i<=n;i++)a[i]=ch[i-1]-'0';
		for(int i=0;i<=15-n;i++)
		{
			dfs(i,i+n);
			if(flag==1)break;
			memset(p,0,sizeof(p));
		}
		if(flag==0)
		{
			cout<<"Impossible"<<'\n';
			continue;
		}
		flag=0;
	}
	return 0;
}
//lishibuhuijizhuyigeshibaizhe,jiuxiangshenmeyemeifashengguo
