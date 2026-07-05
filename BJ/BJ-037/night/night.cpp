#include <bits/stdc++.h>
using namespace std;

const int N=755;

int ans[N], a[N], b[N], c, n, m;
int LCP[N][N], LCS[N][N], pre[N], suf[N];
bool haveans;

void dfs(int l,int r)
{
	if(r-l+1==m)
	{
		for(int i=l;i<=r;i++)
			if(a[i]!=b[i-l+1])
				return;

		haveans=true;
		printf("Yes\n");
		for(int i=n;i>m;i--)
			printf("%d ",ans[i]);
		printf("\n");
		return;
	}

	int lst=a[r+1];
	a[r+1]=a[l]^a[l+1], ans[r-l+1]=1;
	if(!haveans)
		dfs(l+2,r+1);
	a[r+1]=lst;

	lst=a[l-1];
	a[l-1]=a[r]^a[r-1], ans[r-l+1]=2;
	if(!haveans)
		dfs(l-1,r-2);
	a[l-1]=lst;
}

void Move(int& l,int& r,int i,int j,int edlen)
{
	while(r-l+1!=edlen)
	{
		if(l<=i-2)
		{
			a[r+1]=a[l]^a[l+1];
			l += 2, r++;
			printf("1 ");
		}
		else
		{
			a[l-1]=a[r]^a[r-1];
			l--, r -= 2;
			printf("2 ");
		}
	}
}

void work()
{
	scanf("%d %d",&n,&m);
	for(int i=1;i<=n;i++)
		scanf("%d",&a[i]);

	for(int i=1;i<=m;i++)
		scanf("%d",&b[i]);

	if(m==1)
	{
		int tot=0;
		for(int i=1;i<=n;i++)
			tot ^= a[i];

		if(tot==b[1])
		{
			printf("Yes\n");
			for(int i=1;i<=n-m;i++)
				printf("1 ");
			printf("\n");
		}
		else
			printf("No\n");
		return;
	}

	if(c<=2)
	{
		for(int i=n+1;i<=n*2;i++)
			a[i]=a[i-n];

		haveans=false, dfs(n+1,n*2);
		if(!haveans)
			printf("No\n");
		return;
	}

	if(c<=6)
	{
		int tot1=0, tot2=0;
		for(int i=1;i<=n;i++)
			tot1 ^= a[i];

		for(int i=1;i<=m;i++)
			tot2 ^= b[i];

		if(tot1!=tot2)
		{
			printf("No\n");
			return;
		}

		for(int i=1;i<=n;i++)
		{
			int tot=0;
			for(int j=i;j<=n;j++)
			{
				tot ^= a[j];
				if(i==1 && j==n)
					continue;

				if((tot==b[1] || tot==b[2]) && (i-1+(n-j)*2)%3!=0)
				{
					if((tot==b[1])^((i-1+(n-j)*2)%3==2)) //we need to flip
					{
						if((j-i+1)%3==2) //we can flip
						{
							printf("Yes\n");
							for(int i=1;i<=n;i++)
								a[i+n]=a[i];

							int l=n+1, r=n*2;
							Move(l,r,i+n,j+n,j-i+2);
							Move(l,r,(l==i+n?r:l),(l==i+n?r:l),2);
							printf("\n");
							return;
						}
					}
					else
					{
						if((j-i+1)%3==1)
						{
							printf("Yes\n");
							for(int i=1;i<=n;i++)
								a[i+n]=a[i];

							int l=n+1, r=n*2;
							Move(l,r,i+n,j+n,j-i+2);
							Move(l,r,(l==i+n?r:l),(l==i+n?r:l),2);
							printf("\n");
							return;
						}
					}
				}
			}
		}
		printf("No\n");
		return;
	}

	pre[0]=0;
	for(int i=1;i<=n;i++)
		pre[i]=pre[i-1]^a[i];

	suf[n+1]=0;
	for(int i=n;i>=1;i--)
		suf[i]=suf[i+1]^a[i];

	memset(LCP,0,sizeof(LCP));
	for(int i=n;i>=1;i--)
		for(int j=m;j>=1;j--)
			if(a[i]==b[j])
				LCP[i][j]=LCP[i+1][j+1]+1;
			else
				LCP[i][j]=0;

	memset(LCS,0,sizeof(LCS));
	for(int i=1;i<=n;i++)
		for(int j=1;j<=m;j++)
			if(a[i]==b[j])
				LCS[i][j]=LCS[i-1][j-1]+1;
			else
				LCS[i][j]=0;

	//zui hou yi duan keyi bu yong yan zhe tong yi fangxiang, dan wo meishijianle ll
	for(int i=1;i<=n;i++)
		for(int j=i;j<=n;j++)
			if((i-1+(n-j)*2)%3!=0 && i-1+n-j-1<=n-m)
				for(int k=1;k<=m;k++)
					if((pre[i-1]^suf[j+1])==b[k])
					{
						if((i-1+(n-j)*2)%3==1) //we are at left side
						{
							if(LCP[i][k+1]==m-k)
							{
								int reali=i+m-k, now=k-1, nowxor=0, cnt=0;
								if(now==0 && reali==j+1)
								{
									printf("Yes\n");
									for(int i=1;i<=n;i++)
										a[i+n]=a[i];

									int l=n+1, r=n*2;
									Move(l,r,i+n,j+n,m);
									printf("\n");
									return;
								}

								if(now==0)
									continue;

								bool can=false;
								for(int p=j;p>=reali;p--)
								{
									nowxor ^= a[p], cnt++;
									if(cnt%3==2 && b[now]==nowxor && (now!=1 || p==reali))
										nowxor=0, cnt=0, now--;

									if(now==0)
										can=true;
								}

								if(can)
								{
									for(int i=1;i<=n;i++)
										a[i+n]=a[i];

									printf("Yes\n");
									int l=n+1, r=n*2;
									Move(l,r,i+n,j+n,j-i+2);
									now=k-1, nowxor=0, cnt=0;
									int have=1;
									for(int p=j;p>=reali;p--)
									{
										nowxor ^= a[p], cnt++;
										if(cnt%3==2 && b[now]==nowxor && (now!=1 || p==reali))
										{
											Move(l,r,i-have+n,p-1+n,p-i+have+1);
											nowxor=0, cnt=0, now--, have++;
										}
									}
									printf("\n");
									return;
								}
							}
						}
						else
						{
							if(LCS[j][k-1]==k-1)
							{
								int realj=j-k+1, now=k+1, nowxor=0, cnt=0;
								if(now==m+1 && realj==i-1)
								{
									printf("Yes\n");
									for(int i=1;i<=n;i++)
										a[i+n]=a[i];

									int l=n+1, r=n*2;
									Move(l,r,i+n,j+n,m);
									printf("\n");
									return;
								}

								if(now==0)
									continue;

								bool can=false;
								for(int p=i;p<=realj;p++)
								{
									nowxor ^= a[p], cnt++;
									if(cnt%3==2 && b[now]==nowxor && (now!=m || p==realj))
										nowxor=0, cnt=0, now++;

									if(now==m+1)
										can=true;
								}

								if(can)
								{
									for(int i=1;i<=n;i++)
										a[i+n]=a[i];

									printf("Yes\n");
									int l=n+1, r=n*2;
									Move(l,r,i+n,j+n,j-i+2);
									now=k+1, nowxor=0, cnt=0;
									int have=1;
									for(int p=i;p<=realj;p++)
									{
										nowxor ^= a[p], cnt++;
										if(cnt%3==2 && b[now]==nowxor && (now!=m || p==realj))
										{
											Move(l,r,p+1+n,j+have+n,j+have-p+1);
											nowxor=0, cnt=0, now++, have++;
										}
									}
									printf("\n");
									return;
								}
							}
						}
					}
	printf("No\n");
}

int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int T;
	cin >> c >> T;
	while(T--)
		work();
	return 0;
}