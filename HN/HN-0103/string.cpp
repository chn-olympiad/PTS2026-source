#include<bits/stdc++.h>
using namespace std;
#define int long long 

inline int read()
{
	int x(0);
	char ch(getchar());
	while(!isdigit(ch))ch=getchar();
	while(isdigit(ch))x=(x<<3)+(x<<1)+(ch^48),ch=getchar();
	return x;
}

const int N=205,K=3005;

namespace baoli
{

int n,k,val,a[N],sum[N];

inline bool check(int len)
{
	bool vis=false;
	int ans=0,U=(1<<n)-1;
	for(int i=1;i<=len;i++)
		sum[i]=sum[i-1]*2+a[i];
	for(int i=1;i<=len;i++)
		for(int j=i;j<=len;j++)
		{
			int L=j-i+1;
			int num=sum[j]-(sum[i-1]<<L);
			if(num==val&&L==n)
				vis=true;
			else
			{
				if(L<=n)
					num<<=n-L;
				else
					num>>=L-n;
				if(num<val||(num==val&&L<n))
				{
					if((++ans)>k)
						return false;
				}
			}
		}
	return ans==k&&vis==true;
}

bool dfs(int cur,int ed)
{
	if(cur==ed+1)
		return check(ed);
	a[cur]=0;
	if(dfs(cur+1,ed))
		return true;
	a[cur]=1;
	return dfs(cur+1,ed);
}

inline void Work()
{
	n=read(),k=read(),val=0;
	for(int i=1;i<=n;i++)
	{
		char ch(getchar());
		while(ch!='0'&&ch!='1')
			ch=getchar();
		val=val*2+(ch-'0');
	}
	bool flag=false;
	for(int len=n;len<=15;len++)
		if(dfs(1,len)==true)
		{
			for(int i=1;i<=len;i++)
				cout<<a[i];
			cout<<"\n";
			flag=true;
			break;
		}
	if(flag==false)
	{
		cout<<"Impossible\n";
		return ;
	}
	return ;
}

}

namespace A
{

int n,k,f[N][K],val[N];

void output(int i,int j,int tmp)
{
	// cerr<<i<<" "<<j<<" "<<tmp<<"\n";
	if(i==0)
	{
		for(int x=1;x<=n+tmp;x++)
			cout<<"0";
		return ;
	}
	if(f[i][j]==f[i-1][j])
		output(i-1,j,tmp);
	else if(j-val[i]>=0&&f[i][j]==f[i][j-val[i]]+(i+1))
	{
		output(i,j-val[i],tmp);
		cout<<"1";
		for(int x=1;x<=i;x++)
			cout<<"0";
	}
	// else
	// {
	// 	cerr<<"oh no,why?\n";
	// 	cerr<<i<<" "<<j<<" "<<tmp<<"\n";
	// 	assert(0);
	// }
	return ;
}

inline void Work()
{
	n=read(),k=read(),read();
	for(int i=1;i<n;i++)
		val[i]=i*(i+1)/2;
	val[n]=(n+2)*(n-1)/2;
	k-=val[n];
	if(k<0||n==1)
	{
		cout<<"Impossible\n";
		return ;
	}
	for(int j=0;j<=k;j++)
		f[0][j]=1e18;
	f[0][0]=n;
	for(int i=1;i<=n;i++)
		for(int j=0;j<=k;j++)
		{
			f[i][j]=f[i-1][j];
			if(j>=val[i])
				f[i][j]=min(f[i][j],f[i][j-val[i]]+(i+1));
		}
	int ans=1e18,pos=-1,now=0;
	while(k>=0)
	{
		if(f[n][k]+now<ans)
			ans=f[n][k]+now,pos=k;
		k-=(n-1),now++;
	}
	if(ans>=1e17)
		cout<<"Impossible\n";
	else
		output(n,pos,ans-f[n][pos]),cout<<"\n";
	return ;
}

}

// namespace B
// {

// int n,k,f[N][K],val[N];

// void output(int i,int j,int tmp)
// {
// 	cerr<<i<<" "<<j<<" "<<tmp<<"\n";
// 	if(i==0)
// 	{
// 		for(int x=1;x<=n+tmp;x++)
// 			cout<<"1";
// 		return ;
// 	}
// 	if(f[i][j]==f[i-1][j])
// 		output(i-1,j,tmp);
// 	else if(j-val[i]>=0&&f[i][j]==f[i][j-val[i]]+(i+1))
// 	{
// 		output(i,j-val[i],tmp);
// 		cout<<"0";
// 		for(int x=1;x<=i;x++)
// 			cout<<"1";
// 	}
// 	else
// 	{
// 		cerr<<"oh no,why?\n";
// 		cerr<<i<<" "<<j<<" "<<tmp<<"\n";
// 		assert(0);
// 	}
// 	return ;
// }

// int kk;
// inline bool solve(int len)
// {
// 	int k=len*(len-1)/2-kk-val[n];
// 	if(k<0)
// 		return false;
// 	cerr<<len<<" "<<k<<"\n";
// 	for(int j=0;j<=k;j++)
// 		f[0][j]=1e18;
// 	f[0][0]=n;
// 	for(int i=1;i<=n;i++)
// 		for(int j=0;j<=k;j++)
// 		{
// 			f[i][j]=f[i-1][j];
// 			if(j>=val[i])
// 				f[i][j]=min(f[i][j],f[i][j-val[i]]+(i+1));
// 		}
// 	cerr<<"?2\n";
// 	int ans=1e18,pos=-1,now=0;
// 	while(k>=0)
// 	{
// 		if(f[n][k]+now<ans)
// 			ans=f[n][k]+now,pos=k;
// 		k-=(n-1),now++;
// 	}
// 	if(ans>=1e17||ans>len)
// 		return false;
// 	for(int i=1;i<=len-ans;i++)
// 		cout<<"0";
// 	cerr<<"?\n";
// 	output(n,pos,ans-f[n][pos]);
// 	cerr<<"!\n";
// 	cout<<"\n";
// 	return true;
// }

// inline void Work()
// {
// 	n=read(),k=read(),read();
// 	for(int i=1;i<n;i++)
// 		val[i]=i*(i+1)/2;
// 	val[n]=(n+2)*(n-1)/2;
// 	kk=k;
// 	for(int i=1;i<=2*sqrt(k);i++)
// 		if(solve(i)==true)
// 			return ;
// 	cout<<"Impossible\n";
// 	return ;
// }

// }

signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c(read()),t(read());
	if(c<=3)
	{
		while(t--)
			baoli::Work();
	}
	else if(c>=4&&c<=6)
	{
		while(t--)
			A::Work();
	}
	// else
	// {
	// 	while(t--)
	// 		B::Work();
	// }
	return 0;
}

/*
开子文件夹！！！
*/