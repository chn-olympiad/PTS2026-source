# include <cstdio>
# include <cstring>
using namespace std;
const int inf=10000000;
int Tid,T,n,k,a[507],s[507],mi[72],dp2[2007][55][55],s1[5007],ss1,t2[5007],tt2;
int min(int x,int y){return x<y?x:y;}
int dg1(int x,int y)
{
	if(x>y)
	{
		for(int i=1;i<=y-n+1;i++)
		{
			int pan=1;
			for(int j=1;j<=n;j++)
			{
				if(a[j]!=s[i+j-1])
				{
					pan=0;
					break;
				}
			}
			if(pan==1) break;
			if(i==y-n+1) return 0;
		}
		int ans=0;
		for(int i=1;i<=y;i++)
		for(int j=i;j<=y;j++)
		{
			int pan=-1;
			for(int k=1;k<=n&&k<=j-i+1;k++)
			{
				if(a[k]>s[i+k-1])
				{
					pan=1;
					break;
				}
				if(a[k]<s[i+k-1])
				{
					pan=0;
					break;
				}
			}
			if(pan==-1)
			{
				if(j-i+1<n) pan=1;
				else pan=0;
			}
			ans+=pan;
		}
		if(ans!=k) return 0;
		else return 1;
	}
	s[x]=0;
	if(dg1(x+1,y)==1) return 1;
	s[x]=1;
	if(dg1(x+1,y)==1) return 1;
	return 0;
}
void dg2()
{
	memset(dp2,127,sizeof(dp2));
	int p=n*(n+1)/2-1;
	dp2[n*(n+1)/2-1][n-2][n-2]=0;
	for(int i=p;i<=k;i++)
	for(int j=n-2;j>=0;j--)
	for(int t=n-2;t>=0;t--)
	{
		int ans=dp2[i][j][t]+1;
		int j1=min(j+1,n-2);
		dp2[i+j+1][j1][t]=min(dp2[i+j+1][j1][t],ans);
		j1=0;
		dp2[i][j1][t]=min(dp2[i][j1][t],ans);
		int t1=min(t+1,n-2);
		dp2[i+t+1][j][t1]=min(dp2[i+t+1][j][t1],ans);
		t1=0;
		dp2[i][j][t1]=min(dp2[i][j][t1],ans);
	}
	int ans=inf,x=k,y=0,z=0;
	for(int i=0;i<n-1;i++)
	for(int j=0;j<n-1;j++)
	{
		if(dp2[k][i][j]<ans) ans=dp2[k][i][j],y=i,z=j;
	}
	if(ans==inf)
	{
		printf("Impossible\n");
		return;
	}
	ss1=tt2=0;
	for(int i=k;i>=p;i--)
	for(int j=0;j<n-1;j++)
	for(int t=0;t<n-1;t++)
	{
		int ans=dp2[i][j][t]+1;
		int j1=min(j+1,n-2);
		if(i+j+1==x&&j1==y&&t==z&&dp2[x][y][z]==ans)
		{
			s1[++ss1]=0;
			x=i,y=j,z=t;
		}
		j1=0;
		if(i==x&&j1==y&&t==z&&dp2[x][y][z]==ans)
		{
			s1[++ss1]=1;
			x=i,y=j,z=t;
		}
		int t1=min(t+1,n-2);
		if(i+t+1==x&&j==y&&t1==z&&dp2[x][y][z]==ans)
		{
			t2[++tt2]=0;
			x=i,y=j,z=t;
		}
		t1=0;
		if(i==x&&j==y&&t1==z&&dp2[x][y][z]==ans)
		{
			t2[++tt2]=1;
			x=i,y=j,z=t;
		}
	}
	for(int i=1;i<=ss1;i++) printf("%d",s1[i]);
	for(int i=1;i<=n;i++) printf("%d",a[i]);
	for(int i=tt2;i>=1;i--) printf("%d",t2[i]);
	printf("\n");
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	mi[0]=1;
	for(int i=1;i<=60;i++) mi[i]=mi[i-1]*2;
	scanf("%d%d",&Tid,&T);
	for(int happy=1;happy<=T;happy++)
	{
		scanf("%d%d",&n,&k);
		for(int i=1;i<=n;i++)
		{
			char ch=' ';
			while(ch!='0'&&ch!='1') ch=getchar();
			a[i]=ch-'0';
		}
		if(Tid==1)
		{
			int pan=16;
			for(int i=n;i<=15;i++)
			{
				if(dg1(1,i)==1)
				{
					pan=i;
					break;
				}
			}
			if(pan==16) printf("Impossible\n");
			else
			{
				for(int i=1;i<=pan;i++) printf("%d",s[i]);
				printf("\n");
			}
			continue;
		}
		if(Tid==2)
		{
			if(n==1)
			{
				printf("Impossible\n");
				continue;
			}
			dg2();
			continue;
		}
	}
	return 0;
}
