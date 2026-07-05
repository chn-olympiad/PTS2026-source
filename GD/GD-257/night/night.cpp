#include<bits/stdc++.h>
using namespace std;
int n,m,a0[114514],*a=a0+50000,b[255];

bool fl;
int p[255],k;
void dfs(int l,int r)
{
	if(r-l<m)
	{
		fl=true;
		for(int i=1;i<=m;i++)if(a[l+i-1]!=b[i])
		{
			fl=false;
			break;
		}
		if(fl)
		{
			printf("Yes\n");
			for(int i=1;i<=k;i++)printf("%d ",p[i]);
			putchar('\n');
		}
		return;
	}
	int x=a[l];
	a[r+1]=x^a[l+1];
	p[++k]=1;
	dfs(l+2,r+1);
	if(fl)return;
	a[l]=x,a[l+1]=x^a[r+1];
	x=a[r];
	a[l-1]=x^a[r-1];
	p[k]=2;
	dfs(l-1,r-2);
	if(fl)return;
	a[r]=x,a[r-1]=x^a[l-1];
	--k;
}

int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int C,T;
	scanf("%d %d",&C,&T);
	while(T--)
	{
		scanf("%d %d",&n,&m);
		int A=0,B=0;
		for(int i=1;i<=n;i++)scanf("%d",a+i),A^=a[i];
		for(int i=1;i<=m;i++)scanf("%d",b+i),B^=b[i];
		if(A!=B)
		{
			printf("No\n");
			continue;
		}
		if(m==1)
		{
			printf("Yes\n");
			for(int i=1;i<n;i++)printf("1 ");
			putchar('\n');
			continue;
		}
		if(m==2)
		{
			for(int i=1;i<=n;i++)a[i]^=a[i-1];
			bool fll=false; 
			for(int i=1;i<=n;i++)
			{
				for(int j=i,x,y;j<=n;j++)if((x=(j-i+1)%3)&&(y=(n-j-i+1)%3))
				{
					const int in=a[j]^a[i-1],out=a[n]^in;
					if(x==y)
					{
						if(in==b[1]&&out==b[2])
						{
							printf("Yes\n");
							int L=1,l=i,r=j,R=n,aa=1,bb=2;
							while(R-L>1)
							{
								while(l-L>=2)R+=1,L+=2,printf("%d ",aa);
								if(l-L==1&&R-r==0)r=l=L;
								swap(L,R);
								swap(l,r);
								L=-L,R=-R,l=-l,r=-r;
								swap(aa,bb);
							}
							putchar('\n');
							fll=true;
							break;
						}
					}
					else
					{
						if(in==b[2]&&out==b[1])
						{
							printf("Yes\n");
							int L=1,l=i,r=j,R=n,aa=1,bb=2;
							while(R-L>1)
							{
								while(l-L>=2)R+=1,L+=2,printf("%d ",aa);
								if(l-L==1&&R-r==0)r=l=L;
								swap(L,R);
								swap(l,r);
								L=-L,R=-R,l=-l,r=-r;
								swap(aa,bb);
							}
							putchar('\n');
							fll=true;
							break;
						}
					}
				}
				if(fll)break;
			}
			if(fll==false)printf("No\n");
			continue;
		}
		fl=false;
		k=0;
		dfs(1,n);
		if(!fl)printf("No\n");
	}
	return 0;
}
