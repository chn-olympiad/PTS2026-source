#include<bits/stdc++.h>
#define int long long
#define inf 0x3f3f3f3f3f3f3f3f
#define N 205
using namespace std;
int read()
{
	int x=0,fl=1;
	char c=getchar();
	while(c!='-'&&(c<'0'||c>'9'))c=getchar();
	if(c=='-'){fl=-1;c=getchar();}
	while(c>='0'&&c<='9'){x=x*10+c-'0';c=getchar();}
	return x*fl;
}
int n,K;
char s[N];
struct Solvea{
	
	int check(int m)
	{
		for(int x=0;x<(1<<m);x++)
		{
			int Fl=0;
			for(int i=1;i<=m-n+1;i++)
			{
				int fl=1;
				for(int j=1;j<=n;j++)
					fl&=(s[j]-'0')==((x>>(i+j-2))&1);
				Fl|=fl;
			}
			if(!Fl)continue;
			int cnt=0;
			for(int l=1;l<=m;l++)
			{
				int Fl=0;
				for(int r=l;r<=m;r++)
				{
					int k=r-l+1;
					if(k>n)
						cnt++;
					else
					{
						if(s[k]-'0'>((x>>(r-1))&1)&&Fl==0)Fl=1;
						if(s[k]-'0'<((x>>(r-1))&1)&&Fl==0)break;
						if(k==n&&Fl==0)break;
						cnt++;
					}
				}
			}
			if(cnt==K)
			{
				for(int i=0;i<m;i++)
					cout<<((x>>i)&1);
				cout<<'\n';
				return 1;
			}
		}
		return 0;
	}
	void solve()
	{
		n=read();K=read();
		scanf("%s",s+1);
		for(int i=n;i<=15;i++)
			if(check(i))
				return ;
		cout<<"Impossible\n";
		return ;
	}
}A;
struct Solveb{
	struct po{
		int pre,fl;
	}pre[2005][2005][2];
	int val[2005],f[2005][2005][2];
	void solve()
	{
		memset(f,0x3f,sizeof(f));
		n=read();K=read();
		scanf("%s",s+1);
		if(n==1)
		{
			cout<<"Impossible\n";
			return ;
		}
		for(int i=1;i<=K;i++)
		{
			val[i]=(i<n?val[i-1]+i:val[i-1]+n-1);
//			cout<<val[i]<<' ';
		}
//		cout<<'\n';
		if(K<val[n])
		{
			cout<<"Impossible\n";
			return ;
		}
		f[0][0][0]=0;
		for(int i=1;i<=K;i++)
		{
			int fl=(i>=n);
			for(int j=0;j<=K;j++)
			{
				f[i][j][0]=f[i-1][j][0];
				pre[i][j][0]=po{j,0};
				f[i][j][1]=f[i-1][j][1];
				pre[i][j][1]=po{j,1};
				if(j>=val[i])
				{
					if(f[i][j][fl]>f[i][j-val[i]][0]+i+1)
					{
						f[i][j][fl]=f[i][j-val[i]][0]+i+1;
						pre[i][j][fl]=pre[i][j-val[i]][0];
					}
					if(f[i][j][1]>f[i][j-val[i]][1]+i+1)
					{
						f[i][j][1]=f[i][j-val[i]][1]+i+1;
						pre[i][j][1]=pre[i][j-val[i]][1];
					}
				}
			}
		}
//		cout<<f[K][K][1]<<'\n';
		vector<int>vec;
		int x=K,Fl=1;
		for(int i=K;i>=1;i--)
		{
			int y=pre[i][x][Fl].pre;
//			cout<<x<<' '<<i<<' '<<y<<'\n';
			for(int j=1;j<=(x-y)/val[i];j++)vec.push_back(i);
			Fl=pre[i][x][Fl].fl;
			x=y;
		}
		int len=vec.size(),sum=0,Sum=0;
		for(int i=0;i<len;i++)
		{
//			cout<<vec[i]<<' ';
			sum+=vec[i]+1;
			Sum+=val[vec[i]];
		}
//		cout<<sum<<' '<<Sum<<'\n';
		for(int i=0;i<=len-2;i++)
		{
			for(int j=1;j<=vec[i];j++)cout<<0;
			cout<<1;
		}
		for(int i=1;i<=vec[len-1];i++)
			cout<<0;
		cout<<'\n';
		return ;
	}
}B;
struct Solvec{
	void solve()
	{
		n=read();K=read();
		scanf("%s",s+1);
		return ;
	}
}C;
signed main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c=read(),T=read();
	while(T--)
	{
		if(c<=3)
		{
			A.solve();
			continue;
		}
		else if(c<=6)
		{
			B.solve();
			continue;
		}
		else if(c<=9)
		{
			C.solve();
			continue;
		}
	}
	return 0;
}
