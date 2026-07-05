# include <cstdio>
using namespace std;
const int V=250;
int Tid,T,n,m,a[727],b[727],c[727],mi[72],f[272][272],s[50007][4],s1,qz[272];
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	mi[0]=1;
	for(int i=1;i<=60;i++) mi[i]=mi[i-1]*2;
	scanf("%d%d",&Tid,&T);
	if(Tid==4||Tid==5||Tid==6)
	{
		f[1][0]=1;
		s1++;
		s[s1][0]=1,s[s1][1]=0;
		for(int i=1;i<=s1;i++)
		{
			int x=s[i][0],y=s[i][1];
			if(x>0&&x+y<V&&f[x-1][y+2]==0)
			{
				f[x-1][y+2]=1;
				s1++;
				s[s1][0]=x-1,s[s1][1]=y+2,s[s1][2]=2;
			}
			if(y>0&&x+y<V&&f[x+2][y-1]==0)
			{
				f[x+2][y-1]=1;
				s1++;
				s[s1][0]=x+2,s[s1][1]=y-1,s[s1][2]=1;
			}
		}
	}
	for(int happy=1;happy<=T;happy++)
	{
		scanf("%d%d",&n,&m);
		for(int i=1;i<=n;i++) scanf("%d",&a[i]);
		for(int i=1;i<=m;i++) scanf("%d",&b[i]);
		int ans1=0,ans2=0;
		for(int i=1;i<=n;i++) ans1^=a[i];
		for(int i=1;i<=m;i++) ans2^=b[i];
		if(ans1!=ans2)
		{
			printf("No\n");
			continue;
		}
		if(Tid==1||Tid==2)
		{
			int pan=0;
			for(int i=0;i<mi[n-m];i++)
			{
				for(int j=1;j<=n;j++) c[j]=a[j];
				for(int j=1;j<=n-m;j++)
				{
					if(i&mi[j-1])
					{
						int q=c[1]^c[2];
						for(int j=1;j<=n;j++) c[j]=c[j+2];
						c[n-j]=q;
					}
					else
					{
						int q=c[n-j+1]^c[n-j];
						for(int j=n;j>=1;j--) c[j]=c[j-1];
						c[1]=q;
					}
				}
				int pan1=1;
				for(int i=1;i<=m;i++)
				{
					if(c[i]!=b[i])
					{
						pan1=0;
						break;
					}
				}
				if(pan1==0) continue;
				printf("Yes\n");
				for(int j=1;j<=n-m;j++)
				{
					if(i&mi[j-1]) printf("1 ");
					else printf("2 ");
				}
				printf("\n");
				pan=1;
				break;
			}
			if(pan==0) printf("No\n");
			continue;
		}
		if(m==1)
		{
			printf("Yes\n");
			for(int i=1;i<=n-m;i++) printf("1 ");
			printf("\n");
			continue;
		}
		if(m==2)
		{
			for(int i=1;i<=n;i++) qz[i]=qz[i-1]^a[i];
			/*int pan=0;
			for(int i=1;i<=s1;i++)
			{
				int p=s[i][0],q=s[i][1],ans=n-s[i][0]-s[i][1];
				if(ans%2==0) ans=1;
				else ans=2;
				if(((qz[p]^qz[n]^qz[n-q])==b[ans])||((qz[p]^qz[n]^qz[n-q])==b[2-ans]))
				{
					printf("Yes\n");
					for(int j=1;j<n-m;j++) printf("1 ");
					printf("\n");
					pan=1;
					break;
				}
			}
			if(pan==0) printf("No\n");*/
			int pan=0;
			for(int i=1;i<=n;i++)
			for(int j=i;j<=n;j++)
			{
				if((qz[j]^qz[i-1])==b[1]) pan=1;
				if((qz[j]^qz[i-1])==b[2]) pan=1;
			}
			if(pan==1) printf("Yes\n");
			else printf("No\n");
		}
	}
}
