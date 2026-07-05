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
const int N=203,M=3003,O=55;
int n,m,s[N],f[N],p[N][N],c[N],cnt[N][2],to[N][2];
pi h[O+1][N][M][2],g[O+1][N][M][2];
char S[N];
vi st;
int cp(int l,int r,int w)
{
	if(p[l][r]) return p[l][r];
	if(r-l+1<n&&s[r-l+2]==w) return r-l+2<n?-1:1;
	if(r-l+1==n||w>s[r-l+2]) return 1;
	return -1;
}
void Min(pi &x,int y,int z)
{
	if(x.fi>y) x={y,z};
}
void hans(int len,int i,int j,int k,int w)
{
	if(!len) return;
	int cur=h[i][j][k][w].se;
	hans(len-1,cur/4/(m+1)/(n+1),cur/4/(m+1)%(n+1),cur/4%(m+1),cur/2%2);
	st.eb(cur&1);
}
void gans(int len,int i,int j,int k,int w)
{
	if(!len) return;
	int cur=g[i][j][k][w].se;
	if(i<O) gans(len-1,i+1,cur/4/(m+1)%(n+1),cur/4%(m+1),cur/2%2);
	else hans(len-1,cur/4/(m+1)/(n+1),cur/4/(m+1)%(n+1),cur/4%(m+1),cur/2%2);
	st.eb(cur&1);
}
void work()
{
	scanf("%d%d",&n,&m);
	scanf("%s",S+1);
	fo(i,1,n) s[i]=S[i]-'0';
	fo(i,2,n)
	{
		f[i]=f[i-1];
		while(f[i]&&s[f[i]+1]!=s[i]) f[i]=f[f[i]];
		if(s[f[i]+1]==s[i]) f[i]++;
	}
	fo(i,1,n)
	{
		fo(j,i,n)
		{
			if(p[i][j-1]){p[i][j]=p[i][j-1];continue;}
			if(s[j-i+1]==s[j]){p[i][j]=0;continue;}
			if(s[j-i+1]>s[j]) p[i][j]=-1;
			else p[i][j]=1;
		}
	}
	fo(i,0,n) c[i]=cnt[i][0]=cnt[i][1]=0;
	fo(i,1,n)
	{
		fo(j,1,i) if((p[j][i]==0&&i-j+1<n)||p[j][i]<0) c[i]++;
	}
//	fo(i,1,n) printf("%d\n",c[i]);
//	printf("\n");
	fo(i,0,n) fo(j,0,1)
	{
		int x=i;
		while(x&&(x==n||s[x+1]!=j)) x=f[x];
		fo(k,1,i-x) if(cp(k,i,j)<0) cnt[i][j]++;
		if(s[x+1]==j) x++;
		else cnt[i][j]+=j==0;
		to[i][j]=x;
//		printf("  %d %d  %d %d\n",i,j,to[i][j],cnt[i][j]);
	}
	int l=max(m+m,n);
	fo(i,0,O) fo(j,0,n) fo(k,0,m) fo(w,0,1) g[i][j][k][w]={l+1,0};
	fo(i,0,O) fo(j,0,n) fo(k,0,m) fo(w,0,1) h[i][j][k][w]={l+1,0};
	h[0][0][0][0]={0,0};
	fo(i,0,O)
	{
		fo(k,0,m-i*(O+1)) fd(j,n,0) fo(w,0,1) if(h[i][j][k][w].fi<=l) fo(v,0,1)
		{
			int nwi=i+cnt[j][v],nwk=k+nwi+c[to[j][v]];
			if(nwi<=O&&nwk<=m)
			{
				int pos=(((i*(n+1)+j)*(m+1)+k)*2+w)*2+v;
				Min(h[nwi][to[j][v]][nwk][w|(to[j][v]==n)],h[i][j][k][w].fi+1,pos);
				if(nwk+nwi*O<=m) Min(g[O][to[j][v]][nwk+nwi*O][w|(to[j][v]==n)],h[i][j][k][w].fi+1,pos);
			}
		}
	}
	fd(i,O,1)
	{
		Min(g[i][0][0][0],0,0);
		fo(j,0,n) fo(k,0,m) fo(w,0,1) if(g[i][j][k][w].fi<=l) fo(v,0,1)
		{
			int nwk=k+cnt[j][v]*i+c[to[j][v]];
			if(nwk<=m) Min(g[i-1][to[j][v]][nwk][w|(to[j][v]==n)],g[i][j][k][w].fi+1,((j*(m+1)+k)*2+w)*2+v);
		}
	}
	pi ans={l+1,0};
	fo(j,0,n) Min(ans,g[0][j][m][1].fi,j);
	if(ans.fi==l+1) printf("Impossible\n");
	else
	{
		st.clear();
		gans(ans.fi,0,ans.se,m,1);
		for(int x:st) printf("%d",x);
		printf("\n");
//		int sum=0;
//		string u;
//		fo(i,1,n) u+=S[i];
//		fu(i,0,st.size())
//		{
//			string v;
//			fu(j,i,st.size())
//			{
//				v+=st[j]+'0';
//				sum+=v<u;
//			}
//		}
//		printf("%d %d\n",sum,m);
//		assert(sum==m);
//		printf("%d\n",ans);
	}
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int T;scanf("%*d%d",&T);
	while(T--) work();
}
