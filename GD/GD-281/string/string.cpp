#include<bits/stdc++.h>
using namespace std;
int C,T,n,c,K,ky,q0,f[3005][3005],q[3005][3005][3];
string s,zs,t,an;
void hi(int x)
{
	if(ky)return ;
	if(x>c)
	{
		int h=0,hh=0;
		for(int i=0;i<c;i++)
		{
			zs="";
			for(int j=i;j<c;j++)
			{
				zs+=t[j];
				if(zs==s)hh=1;
				else if(zs<s)h++;
			}
		}
		if(h==K&&hh)
		{
//			cout<<t<<' '<<("0"<t)<<' '<<h<<' '<<hh<<'\n';
			ky=1;
			an=t;
		}
		return ;
	}
	t[x-1]='0';
	hi(x+1);
	t[x-1]='1';
	hi(x+1);
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>C>>T;
	while(T--)
	{
		ky=0;
		cin>>n>>K>>s;
		q0=s[0]-'0';
		t="";
		for(int i=1;i<n;i++)t+=' ',q0|=s[i]-'0';
		for(c=n;c<=15&&!ky;c++)t+=' ',hi(1);
		if(ky)
		{
			cout<<an<<'\n';
			continue;
		}
		if(!q0)
		{
			if(K<(1+n)*n/2-1)
			{
				cout<<"Impossible\n";
				continue;
			}
			for(int i=0;i<=K;i++)for(int j=0;j<=K;j++)f[i][j]=INT_MAX/3;
			f[(1+n)*n/2-1][n]=n;
			for(int i=(1+n)*n/2-1;i<K;i++)
			{
				for(int j=K;j>=0;j--)
				{
					if(f[i][j]==INT_MAX/3)continue;
//					cout<<i<<' '<<j<<' '<<f[i][j]<<" "<<q[i][j][0]<<' '<<q[i][j][1]<<" "<<q[i][j][2]<<'\n';
					if(j+1<n)
					{
						if(i+j+1<=K)
						{
							if(f[i][j]+1<f[i+j+1][j+1])
							{
								f[i+j+1][j+1]=f[i][j]+1;
								q[i+j+1][j+1][0]=i;
								q[i+j+1][j+1][1]=j;
								q[i+j+1][j+1][2]=0;
							}
						}
					}
					else
					{
						if(i+n-1<=K)
						{
//							cout<<f[i+n-1][j+1]<<'\n';
							if(f[i][j]+1<f[i+n-1][j+1])
							{
								f[i+n-1][j+1]=f[i][j]+1;
								q[i+n-1][j+1][0]=i;
								q[i+n-1][j+1][1]=j;
								q[i+n-1][j+1][2]=0;
							}
						}
					}
					if(f[i][j]+1<f[i][0])
					{
						f[i][0]=f[i][j]+1;
						q[i][0][0]=i;
						q[i][0][1]=j;
						q[i][0][2]=1;
					}
				}
			}
//			cout<<"89543859038950348580\n";
//			return 0;
			int zx=INT_MAX/3,x,y,dx,dy;
			for(int i=0;i<=K;i++)
			{
				if(f[K][i]<zx)
				{
					zx=f[K][i];
					x=K,y=i;
				}
			}
			an="";
			while(f[x][y]>n)
			{
				dx=q[x][y][0],dy=q[x][y][1];
				an+=q[x][y][2]+'0';
				x=dx,y=dy;
			}
			cout<<s;
			for(int i=an.size()-1;i>=0;i--)cout<<an[i];
			cout<<'\n';
			continue;
		}
		cout<<"Impossible\n";
	}
	return 0;
}
