#include<bits/stdc++.h>
#define fo(i,l,r) for(int i=(l);i<=(r);++i)
#define fd(i,l,r) for(int i=(l);i>=(r);--i)
#define fu(i,l,r) for(int i=(l);i<(r);++i)
#define pi pair<int,int>
#define eb emplace_back
#define vi vector<int>
#define fi first
#define se second
#define ll long long
using namespace std;
const int N=253;
int n,m,a[N],b[N],s[N],o,L[N][N],R[N][N],c[N],ok;
pi p[N];
int typ;
int rch[N][N][N];
bool chk(int len)
{
	int U=0,V=m;
	o=0;
	for(int i=(len&1)?len:len-1;i>=1;i-=2)
	{
		fo(j,1,c[i]) U++,p[++o]={b[U],1<<i};
	}
	reverse(p+1,p+o+1);
	for(int i=(len&1)?len-1:len;i>=1;i-=2)
	{
		fo(j,1,c[i]) p[++o]={b[V],1<<i},V--;
	}
	V=m-V;
//	fo(i,1,o) printf(" %d %d\n",p[i].fi,p[i].se);
//	printf("\n");
	fo(i,0,n)
	{
		L[i][0]=i;
		fo(j,1,o)
		{
			L[i][j]=L[i][j-1]-p[j].se*2;
			while(L[i][j]>=0&&(s[L[i][j-1]]^s[L[i][j]])!=p[j].fi) L[i][j]-=3;
		}
	}
	fo(i,0,n)
	{
		R[i][0]=i;
		fo(j,1,o)
		{
			R[i][j]=R[i][j-1]+p[o+1-j].se;
			while(R[i][j]<=n&&(s[R[i][j-1]]^s[R[i][j]])!=p[o+1-j].fi) R[i][j]+=3;
		}
	}
//	printf("   %d %d %d\n",U,V,m);
	fo(l,1,n)
	{
		int r=l+(m-U-V)-1;
		if(r>n) break;
		int eq=1;
		fo(i,l,r) if(a[i]!=b[U+i-l+1]) eq=0;
		if(!eq) continue;
		fu(i,0,o) if(L[l-1][i]>=0&&R[r][o-i-1]<=n)
		{
			if(rch[p[i+1].se][L[l-1][i]][n-R[r][o-i-1]])
			{
//				printf("  %d %d %d %d %d\n",l,r,i,L[l-1][i],R[r][o-i-1]);
				ok=1;
				printf("Yes\n");
				vi C,S,T;
				fo(k,1,i) C.eb(L[l-1][k-1]-L[l-1][k]);
				C.eb(L[l-1][i]+n-R[r][o-i-1]);
				fd(k,o-i-1,1) C.eb(R[r][k]-R[r][k-1]);
				int cur=0,mid=i+1;
//				fo(j,1,len) printf("%d ",c[j]);
//				printf("\n");
//				fo(j,1,o) printf("%d ",C[j-1]);
//				printf("\n");
				fd(j,len,1)
				{
					if(j==1)
					{
						fd(k,o,1)
						{
							fo(w,1,p[k].se/2) T.eb(2);
							if(k>mid)
							{
								fo(w,1,(C[k-1]-p[k].se)/3) T.eb(1),T.eb(2),T.eb(2);
							}
							if(k<mid)
							{
								fo(w,1,(C[k-1]/2-p[k].se)/3) T.eb(1),T.eb(2),T.eb(2);
							}
						}
						break;
					}
					fo(k,1,cur+c[j]) T.eb((j&1)?2:1);
					cur=(cur+c[j])*2;
//					printf("   %d\n",T.size());
				}
				fo(k,1,mid-1)
				{
					fo(w,1,C[k-1]/2) T.eb(1);
				}
				int u=L[l-1][i],v=n-R[r][o-i-1];
//				printf("%d %d %d\n",p[mid].se,u,v);
//				printf("%d %d\n",S.size(),T.size());
				while(rch[p[mid].se][u][v]!=3)
				{
					if(rch[p[mid].se][u][v]==1) S.eb(1),u-=2,v++;
					else S.eb(2),u++,v-=2;
				}
				while(T.size()) S.eb(T.back()),T.pop_back();
				if(typ)
				{
					for(int &x:S) x=3-x;
				}
				S.resize(n-m);
				for(int x:S) printf("%d ",x);
				printf("\n");
//				fo(j,1,n-m) printf("1 ");
//				printf("\n");
				return 1;
			}
		}
	}
	return 0;
}
void dfs(int x,int y,int z)
{
	if(ok) return;
	if(y>n||z>m) return;
	if(x>1)
	{
		if(chk(x-1)) return;
	}
	fo(i,1,n) c[x]=i,dfs(x+1,y+(i<<x)-i,z+i);
}
bool Work(int tp)
{
//	printf("@%d\n",tp);
	typ=tp;
	fo(i,1,n) s[i]=s[i-1]^a[i];
	dfs(1,m,0);
	return ok;
}
void work()
{
	scanf("%d%d",&n,&m);
	fo(i,1,n) scanf("%d",&a[i]);
	fo(i,1,m) scanf("%d",&b[i]);
	if(n==m)
	{
		fo(i,1,n) if(a[i]!=b[i]){printf("No\n");return;}
		printf("Yes\n\n");
		return;
	}
	int al=0;
	fo(i,1,n) al^=a[i];
	fo(i,1,m) al^=b[i];
	if(al){printf("No\n");return;}
	ok=0;
	if(Work(0)) return;
	reverse(a+1,a+n+1);
	reverse(b+1,b+m+1);
	if(Work(1)) return;
	printf("No\n");
}
int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	fu(i,0,N)
	{
		rch[i][0][i]=3;
		fu(j,i,N-1)
		{
			fo(k,0,j) if(rch[i][k][j-k])
			{
				if(k) rch[i][k-1][j-k+2]=2;
				if(j-k) rch[i][k+2][j-k-1]=1;
			}
		}
	}
	int T;scanf("%*d%d",&T);
	while(T--) work();
}
