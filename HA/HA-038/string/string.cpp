#include<bits/stdc++.h>
using namespace std;
//priority_queue<int>q;
inline int read(){int x=0,f=1;char c=getchar();while(c<'0'||c>'9'){if(c=='-')f=-1; c=getchar();}while(c>='0'&&c<='9'){x*=10;x+=(c-'0');c=getchar();}return x*f;}
int t,n,k,c;
char a[3010],s[3010];
char a1[3010];

inline bool check(char A[],char B[])//1是A小，0是B小 
{
	int pt=1,cnt=0;
	while(1)
	{
		cnt++;
		if(B[pt]==0)
			return 0; 
		if(A[pt]==0)
			return 1;
		if(A[pt]==B[pt])
			pt++;
		else
			return A[pt]<B[pt];
		if(cnt>=n*4)
			break;
	}
	return 1;
}

inline void work()
{
	cin>>n>>k;
	int fl0=1; 
	for(int i=1;i<=3000;i++)
		a[i]=0;
	for(int i=1;i<=n;i++)
	{
		cin>>a[i];
		if(a[i]!='0')
			fl0=0;
	}
		
	if(c==1||c==2||c==3)//暴力 
	{
		for(int kk=n;kk<=15;kk++)
		{
			int ls=pow(2,kk);
			for(int i=0;i<ls;i++)
			{
				int cut=0;
				for(int l=1;l<=kk;l++)
				{
					if((i>>(l-1))&1)
						s[l]='1';
					else
						s[l]='0';
				}
				int fl=0;
				for(int l=1;l<=kk;l++)
				{
					for(int j=l+n-1;j<=kk;j++)
					{
						int ls=0;
						for(int p=l;p<=j;p++)
							if(s[p]!=a[p-l+1])
								ls=1;
						if(ls==0)
							fl=1;
					}
				}	
				if(fl==0)
					continue;	
				for(int l=1;l<=kk;l++)
				{
					for(int j=l;j<=kk;j++)
					{
						int cnt=0;
						for(int p=l;p<=j;p++)
							a1[++cnt]=s[p];
						if(check(a1,a))
							cut++;
						for(int p=1;p<=cnt;p++)
							a1[p]=0;
					}
				}
				if(cut==k)
				{
					for(int l=1;l<=kk;l++)
						cout<<s[l];
					cout<<'\n';
					return;
				}
			}
		}	
		cout<<"Impossible"<<'\n';
		return;
	}
	
	if(c==4||c==5||c==6)//全是0 
	{
		
		string ans="",d="";
		if(n==1)
		{
			cout<<"Impossible"<<'\n';
			return ;
		}
		int op=(n*(n-1))/2+n-1,minn=1e9;
		if(k<op)
		{
			cout<<"Impossible"<<'\n';
			return ;
		}
		k-=op;
		for(int i=1;i<=n;i++)
			ans+='0';
		
		for(int i=0;i<=k/(n-1)+1;i++)
		{
			int ls=k-(i*(n-1));
			int pt=0,cnt=0;
			int len=i; 
			string lss;
			if(ls==0)
			{
				if(len<minn)
				{
					minn=len; 
					d=ans+lss;
				}
				break;
			}
			while(1)
			{
				pt++;len++;
				if(cnt+min(pt,n-1)<=ls)
					cnt+=min(pt,n-1),lss+='0';
				else
					pt=0,lss+='1';
				if(cnt==ls)
					break;
				if(cnt>ls||len>=3002)
					break;
			}
			if(cnt!=ls)
				continue;
			if(len<minn)
			{
				minn=len; 
				d=ans+'1'+lss;
			}
			ans+='0';
		}
		
		if(minn!=1e9)
			cout<<d<<'\n';
		else
			cout<<"Impossible"<<'\n';
		return ;
	}
	
	cout<<"Impossible"<<'\n';
	return ;
}

int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;
	while(t--)
	{
		work();
	}
	return 0;
}
