#include<cstdio>
#include<iostream>
#include<algorithm>
using namespace std;
const int N=2010,inf=1e9+7;
int id,T,n,m,a[N],b[N],s1,ans[N],anss,ans1[N],ans2;
int f[N][2],lst[N][2][3];
int f1[N][N][2][2],lst1[N][N][2][2][4];
bool bzz=0;
int calc()
{
	int s=0,bz1=0;
	for(int i=1;i<=anss;i++)
	{
		for(int j=i;j<=anss;j++)
		{
			int bz=0;
			for(int k=i;k<=j&&k-i+1<=n;k++)
			{
				if(ans[k]<a[k-i+1]){bz=1;break;}
				if(ans[k]>a[k-i+1]){bz=-1;break;}
			}
			if(j-i+1<n&&bz==0) bz=1;
			if(j-i+1==n&&bz==0) bz1=1;
			if(bz==1) s++;
		}
	}
	return bz1*s;
}
void dg(int x)
{
	anss=x-1;
	for(int i=1;i<x;i++) ans[i]=b[i];
	int sum=calc();
	if(sum==m&&x-1<ans2)
	{
		ans2=anss;
		for(int i=1;i<=ans2;i++) ans1[i]=ans[i];
		return;
	}
	if(sum>m) return;
	if(x>15) return;
	b[x]=0;
	dg(x+1);
	b[x]=1;
	dg(x+1);
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
    scanf("%d%d",&id,&T);
    while(T--)
    {
        scanf("%d%d",&n,&m),s1=0;
        for(int i=1;i<=n;i++) scanf("%1d",&a[i]),s1+=a[i];
        if(s1==0&&n>2)
        {
            for(int i=0;i<=m;i++) f[i][0]=f[i][1]=inf;
            f[0][0]=0;
            for(int i=0;i<=m;i++)
            {
                for(int j=1;j<=m;j++)
                {
                    int s;
					if(j>n-1) s=(n-1)*(j+1)-n*(n-1)/2;
					else s=j*(j+1)/2;
                    if(i+s<=m)
                    {
                        if(f[i][0]+j+(i>0)<f[i+s][j>=n]) f[i+s][j>=n]=f[i][0]+j+(i>0),lst[i+s][j>=n][0]=i,lst[i+s][j>=n][1]=j,lst[i+s][j>=n][2]=0;
                        if(f[i][1]+j+(i>0)<f[i+s][1]) f[i+s][1]=f[i][1]+j+(i>0),lst[i+s][1][0]=i,lst[i+s][1][1]=j,lst[i+s][1][2]=1;
                    }
                    else break;
                }
            }
            if(f[m][1]==inf){printf("Impossible\n");continue;}
            anss=0;
            int nw=m,ty1=1;
            while(nw)
            {
                int to=lst[nw][ty1][0];
                if(anss) ans[++anss]=1;
                for(int j=1;j<=lst[nw][ty1][1];j++) ans[++anss]=0;
                ty1=lst[nw][ty1][2],nw=to;
            }
            reverse(ans+1,ans+anss+1);
            for(int i=1;i<=anss;i++) printf("%d",ans[i]);
            printf("\n");
//            printf("%d %d\n",m,calc());
            continue;
        }
        if(s1==n&&n>2)
        {
            for(int i=0;i<=m;i++)
            {
                for(int j=0;j<=m;j++) f1[i][j][0][0]=f1[i][j][0][1]=f1[i][j][1][0]=f1[i][j][1][1]=inf;
            }
            f1[0][0][0][0]=0;
            f1[0][0][1][0]=0;
            for(int i=0;i<=m;i++)
            {
                for(int k=0;k<=m;k++)
                {
                    for(int j=1;j<=m;j++)
                    {
                        int s=j*(j+1)/2+k*j;
                        if(i+s<=m&&f1[i][k][1][0]+j<f1[i+s][k+j][0][0])
                        {
                            f1[i+s][k+j][0][0]=f1[i][k][1][0]+j;
                            lst1[i+s][k+j][0][0][0]=i;
                            lst1[i+s][k+j][0][0][1]=k;
                            lst1[i+s][k+j][0][0][2]=0;
                            lst1[i+s][k+j][0][0][3]=j;
                        }
                        if(i+s<=m&&f1[i][k][1][1]+j<f1[i+s][k+j][0][1])
                        {
                            f1[i+s][k+j][0][1]=f1[i][k][1][1]+j;
                            lst1[i+s][k+j][0][1][0]=i;
                            lst1[i+s][k+j][0][1][1]=k;
                            lst1[i+s][k+j][0][1][2]=1;
                            lst1[i+s][k+j][0][1][3]=j;
                        }
                        if(i+s>m) break;
                    }
                    for(int j=1;j<=m;j++)
                    {
                        int s;
                        if(j>n-1) s=(n-1)*(j+1)-n*(n-1)/2;
                        else s=j*(j+1)/2;
                        s+=k*j;
                        if(i+s<=m&&f1[i][k][0][0]+j<f1[i+s][k+min(j,n-1)][1][j>=n])
                        {
                            f1[i+s][k+min(j,n-1)][1][j>=n]=f1[i][k][0][0]+j;
                            lst1[i+s][k+min(j,n-1)][1][j>=n][0]=i;
                            lst1[i+s][k+min(j,n-1)][1][j>=n][1]=k;
                            lst1[i+s][k+min(j,n-1)][1][j>=n][2]=0;
                            lst1[i+s][k+min(j,n-1)][1][j>=n][3]=j;
                        }
                        if(i+s<=m&&f1[i][k][0][1]+j<f1[i+s][k+min(j,n-1)][1][1])
                        {
                            f1[i+s][k+min(j,n-1)][1][1]=f1[i][k][0][1]+j;
                            lst1[i+s][k+min(j,n-1)][1][1][0]=i;
                            lst1[i+s][k+min(j,n-1)][1][1][1]=k;
                            lst1[i+s][k+min(j,n-1)][1][1][2]=1;
                            lst1[i+s][k+min(j,n-1)][1][1][3]=j;
                        }
                        if(i+s>m) break;
                    }
                }
            }
            int ans1=inf,nw=m,nw1=0,ty1=1,ty2=0;
            for(int i=0;i<=m;i++)
            {
                if(f1[m][i][0][1]<ans1) ans1=f1[m][i][0][1],nw1=i,ty1=1,ty2=0;
                if(f1[m][i][1][1]<ans1) ans1=f1[m][i][1][1],nw1=i,ty1=1,ty2=1;
            }
            if(ans1==inf){printf("Impossible\n");continue;}
            anss=0;
            while(nw)
            {
                int to=lst1[nw][nw1][ty2][ty1][0],to1=lst1[nw][nw1][ty2][ty1][1];
                for(int j=1;j<=lst1[nw][nw1][ty2][ty1][3];j++) ans[++anss]=ty2;
                ty1=lst1[nw][nw1][ty2][ty1][2],nw=to,nw1=to1,ty2^=1;
            }
            reverse(ans+1,ans+anss+1);
            for(int i=1;i<=anss;i++) printf("%d",ans[i]);
            printf("\n");
//            printf("%d %d\n",m,calc());
            continue;
        }
        bzz=0,ans2=inf;dg(1);
        if(ans2==inf) printf("Impossible");
        else for(int i=1;i<=ans2;i++) printf("%d",ans1[i]);
        printf("\n");
    }
}
