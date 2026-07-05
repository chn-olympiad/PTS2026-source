#include <bits/stdc++.h>
using namespace std;
int tid;
int n,m;
int a[755],b[755];
bool dpL[755][755][2];
int preL[755][755][2];
bool dpR[755][755][2];
int preR[755][755][2];
void moveL(int &l,int &r,bool en)
{
	while(1)
	{
		if(!r)
		{
			if(l==1 || !en) return;
			assert(l>=2),printf("1 "),l-=2,r+=1;
		}
		if(r>=2) printf("2 "),l+=1,r-=2;
		else assert(l>=2),printf("1 "),l-=2,r+=1;
	}
}
void moveR(int &l,int &r,bool en)
{
	while(1)
	{
		if(!l)
		{
			if(r==1 || !en) return;
			assert(r>=2),printf("2 "),l+=1,r-=2;
		}
		if(l>=2) printf("1 "),l-=2,r+=1;
		else assert(r>=2),printf("2 "),l+=1,r-=2;
	}
}
bool print(int y,int l,int opl,int r,int opr)
{
	//~ printf("print(%d,%d,%d,%d,%d)\n",y,l,opl,r,opr);
	printf("Yes\n");
	static pair<int,int> stkl[755];
	static pair<int,int> stkr[755];
	static int L[755],R[755];
	int topl=0,topr=0;
	
	auto workL=[&]()
	{
		for(int j=m+1;j<y;j++)
		{
			int res=preL[l][j][opl];
			stkl[++topl]={l,(res>>1)-1};
			l=res>>1;opl=res&1;
			
			int ll=stkl[topl].first,rr=stkl[topl].second;
			//~ printf("stkl : %d %d\n",ll,rr);
			L[topl]=max(0,min(rr-ll+1,rr-n));
			R[topl]=rr-ll+1-L[topl];
		}
		for(int i=1;i<=topl;i++)
		{
			if(L[i]==1 && R[i]==0) continue;
			moveR(L[i],R[i],false);
		}
		for(int i=topl;i>=1;i--) moveL(L[i],R[i],true);
	};

	auto workR=[&]()
	{
		for(int j=m+m;j>y;j--)
		{
			int res=preR[r][j][opr];
			//~ printf("res=%d\n",res);
			stkr[++topr]={(res>>1)+1,r};
			r=res>>1;opr=res&1;
			
			int ll=stkr[topr].first,rr=stkr[topr].second;
			//~ printf("stkr : %d %d\n",ll,rr);
			R[topr]=max(0,min(rr-ll+1,n+n-ll+1));
			L[topr]=rr-ll+1-R[topr];
		}
		for(int i=1;i<=topr;i++)
		{
			if(R[i]==1 && L[i]==0) continue;
			moveL(L[i],R[i],false);
		}
		for(int i=topr;i>=1;i--) moveR(L[i],R[i],true);
	};
	
	if(l<=n) workL(),workR();
	else workR(),workL();
	
	printf("\n");
	return true;
}
bool check(int x,int y) // pin a[x] and b[y]
{
	//~ printf("check(%d,%d)\n",x,y);
	assert(n<x && x<=n+n && m<y && y<=m+m);
	
	for(int j=y;j>=m+1;j--) for(int i=x;i>=x-n+1;i--) dpL[i][j][0]=dpL[i][j][1]=0;
	dpL[x][y][0]=1;
	for(int j=y;j>=m+1;j--)
	{
		for(int i=x;i>=x-n+1;i--)
		{
			//~ printf("dpL[%d][%d]={%d,%d}\n",i,j,(int)dpL[i][j][0],(int)dpL[i][j][1]);
			for(int k=i-1,sum=a[k];k>=x-n+1;k--,sum^=a[k])
			{
				if(sum!=b[j-1]) continue;
				int L=max(0,min(i-k,i-n-1));
				int R=i-k-L;
				if(((L-R)%3+3)%3!=1) continue;
				if(L==1 && R==0)
				{
					if(dpL[i][j][0]) dpL[k][j-1][0]=1,preL[k][j-1][0]=i<<1|0;
				}
				else
				{
					if(dpL[i][j][0]) dpL[k][j-1][1]=1,preL[k][j-1][1]=i<<1|0;
					if(dpL[i][j][1]) dpL[k][j-1][1]=1,preL[k][j-1][1]=i<<1|1;
				}
			}
		}
	}
	//~ printf("\n");
	for(int j=y;j<=m+m;j++) for(int i=x;i<=x+n-1;i++) dpR[i][j][0]=dpR[i][j][1]=0;
	dpR[x][y][0]=1;
	for(int j=y;j<=m+m;j++)
	{
		for(int i=x;i<=x+n-1;i++)
		{
			//~ printf("dpR[%d][%d]={%d,%d}\n",i,j,(int)dpR[i][j][0],(int)dpR[i][j][1]);
			for(int k=i+1,sum=a[k];k<=x+n-1;k++,sum^=a[k])
			{
				if(sum!=b[j+1]) continue;
				int R=max(0,min(k-i,n+n-i));
				int L=k-i-R;
				//~ printf("i=%d j=%d k=%d L=%d R=%d\n",i,j,k,L,R);
				if(((R-L)%3+3)%3!=1) continue;
				if(R==1 && L==0)
				{
					if(dpR[i][j][0]) dpR[k][j+1][0]=1,preR[k][j+1][0]=i<<1|0;
				}
				else
				{
					if(dpR[i][j][0]) dpR[k][j+1][1]=1,preR[k][j+1][1]=i<<1|0;
					if(dpR[i][j][1]) dpR[k][j+1][1]=1,preR[k][j+1][1]=i<<1|1;
				}
			}
		}
	}
	
	for(int l=x-n+1,r=x;l<=x;l++,r++)
	{
		if(dpL[l][m+1][0] && dpR[r][m+m][0]) return print(y,l,0,r,0);
		if(dpL[l][m+1][0] && dpR[r][m+m][1]) return print(y,l,0,r,1);
		if(dpL[l][m+1][1] && dpR[r][m+m][0]) return print(y,l,1,r,0);
		if(dpL[l][m+1][1] && dpR[r][m+m][1]) return print(y,l,1,r,1);
	}
	return false;
}
namespace Sub1
{
	int k;
	int c[755];
	bool check(int s)
	{
		int l=n+1,r=n+n;
		for(int i=1;i<=n*3;i++) c[i]=a[i];
		for(int i=0;i<k;i++)
		{
			if(s>>i&1) c[--l]=c[r]^c[r-1],r-=2;
			else c[++r]=c[l]^c[l+1],l+=2;
		}
		for(int i=l;i<=r;i++) if(c[i]!=b[i-l+1]) return false;
		return true;
	}
	void solve()
	{
		k=n-m;
		for(int s=0;s<(1<<k);s++)
		{
			if(!check(s)) continue;
			printf("Yes\n");
			for(int i=0;i<k;i++) printf("%d ",(s>>i&1)+1);
			printf("\n");
			return;
		}
		printf("No\n");
	}
	void solve2()
	{
		int sum=0;
		for(int i=1;i<=n;i++) sum^=a[i];
		if(sum==b[1])
		{
			printf("Yes\n");
			for(int i=1;i<=n-1;i++) printf("1 ");
			printf("\n");
		}
		else printf("No\n");
	}
	int ok[255][255][255][2];
	void init(int n)
	{
		ok[1][1][0][0]=1;
		ok[0][1][1][1]=1;
		for(int s=3;s<=n;s++)
		{
			for(int i=0;i<=s;i++)
			{
				for(int j=1;i+j<=s;j++)
				{
					int k=s-i-j;
					for(int o:{0,1})
					{
						if(i>=2 && ok[i-2][j][k+1][o]) ok[i][j][k][o]=1;
						if(!i && j>=2 && ok[j-2][k][1][o^1]) ok[i][j][k][o]=1;
						if(k>=2 && ok[i+1][j][k-2][o]) ok[i][j][k][o]=2;
						if(!k && j>=2 && ok[1][i][j-2][o^1]) ok[i][j][k][o]=2;
					}
				}
			}
		}
	}
	void print(int x,int y,int z,int o)
	{
		//~ printf("print(%d,%d,%d,%d)\n",x,y,z,o);
		printf("Yes\n");
		while(!((x==1 && y==1 && z==0 && o==0) || (x==0 && y==1 && z==1 && o==1)))
		{
			//~ printf("x=%d y=%d z=%d o=%d\n",x,y,z,o);
			assert(ok[x][y][z][o]);
			printf("%d ",ok[x][y][z][o]);
			if(ok[x][y][z][o]==1)
			{
				if(x>=2) x-=2,z+=1;
				else x=y-2,y=z,z=1,o^=1;
			}
			else
			{
				if(z>=2) z-=2,x+=1;
				else z=y-2,y=x,x=1,o^=1;
			}
		}
		printf("\n");
	}
	void solve3()
	{
		if(m==1)
		{
			solve2();
			return;
		}
		assert(m==2);
		int sum=0;
		for(int i=1;i<=n;i++) sum^=a[i];
		for(int i=1;i<=m;i++) sum^=b[i];
		if(sum)
		{
			printf("No\n");
			return;
		}
		for(int l=1;l<=n;l++)
		{
			for(int r=l,sum=a[r];r<=l+n-2;r++,sum^=a[r])
			{
				if(sum!=b[1]) continue;
				if(r<=n)
				{
					if(ok[l-1][r-l+1][n-r][1])
					{
						print(l-1,r-l+1,n-r,1);
						return;
					}
				}
				else
				{
					if(ok[r-n][n-(r-l+1)][n-l+1][0])
					{
						print(r-n,n-(r-l+1),n-l+1,0);
						return;
					}
				}
			}
		}
		printf("No\n");
	}
}
void solve()
{
	cin>>n>>m;
	for(int i=1;i<=n;i++) scanf("%d",&a[i]),a[i+n]=a[i+n+n]=a[i];
	for(int i=1;i<=m;i++) scanf("%d",&b[i]),b[i+m]=b[i+m+m]=b[i];
	//~ cout<<check(10,4)<<endl;
	//~ return;
	if(1<=tid && tid<=2)
	{
		Sub1::solve();
		return;
	}
	if(3<=tid && tid<=3)
	{
		Sub1::solve2();
		return;
	}
	if(4<=tid && tid<=6)
	{
		Sub1::solve3();
		return;
	}
	if(7<=tid && tid<=16)
	{
		for(int i=n+1;i<=n+n;i++) for(int j=m+1;j<=m+m;j++)
		{
			if(a[i-1]!=1 || a[i]!=1 || a[i+1]!=1) continue;
			if(b[j-1]!=1 || b[j]!=1 || b[j+1]!=1) continue;
			if(check(i,j)) return;
		}
		printf("No\n");
		return;
	}
	for(int i=1;i<=n;i++) for(int j=1;j<=m;j++)
	{
		if(a[i]!=b[j]) continue;
		if(check(i+n,j+m)) return;
	}
	printf("No\n");
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	int t;
	cin>>tid>>t;
	if(4<=tid && tid<=6) Sub1::init(250);
	while(t--) solve();
}
