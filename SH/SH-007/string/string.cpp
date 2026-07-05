#include<bits/stdc++.h>
using namespace std;
const int N=1e7+5;
bool f[55][55][2][4][55][505];
bool f1[55][2][4][105][2005];
bool flAB;
char s[205];
int head,tail,n,k,mx[205];
struct T{int l,r,t,t1,c,k,d;}stk[N],now;
bool ans[30005];
void upd(int l,int r,int t,int t1,int c,int kk,int d)
{
	if(kk>k)return;
	if(l==r+1)l=1,r=0;
	if(flAB)
	{
		int x=l-1;
		l-=x,r-=x;
		if(!f1[r-l+1][t][t1][c][kk])
		{
			f1[r-l+1][t][t1][c][kk]=1;
			stk[++tail]={l,r,t,t1,c,kk,d};
		}
		return;
	}
	if(!f[l][r][t][t1][c][kk])
	{
		f[l][r][t][t1][c][kk]=1;
		stk[++tail]={l,r,t,t1,c,kk,d};
	}
}
bool upd1(int l,int r,int t,int t1,int c,int kk,int d)
{
	if(kk>k)return 0;
	if(l==r+1)l=1,r=0;
	if(flAB)
	{
		int x=l-1;
		l-=x,r-=x;
	}
	return l==now.l&&r==now.r&&t==now.t&&t1==now.t1&&c==now.c&&kk==now.k&&d==now.d;
}
bool chk(int l)
{
	int ss=0;
	for(int i=1;i<=l;i++)
	{
		int lcp=0;
		for(int j=i;j<=l&&j-i+1<=n;j++)
		{
			if(ans[j]==s[j-i+1])lcp++;
			else break;
		}
		if(lcp==n)ss+=n-1;
		else if(i+lcp>l)ss+=lcp;
		else
		{
			if(ans[i+lcp]>s[1+lcp])ss+=lcp;
			else ss+=l-i+1;
		}
	}
	return ss==k;
}
void solve()
{
	cin>>n>>k>>s+1;
	for(int i=1;i<=n;i++)s[i]-='0';
	s[n+1]=0;
	mx[n+1]=0;
	for(int i=1;i<=n;i++)
	{
		mx[i]=0;
		for(int j=i;j<=n;j++)
		{
			if(s[j]==s[j-i+1])mx[i]=j-i+1;
			else break;
		}
	}
	flAB=1;
	for(int i=2;i<=n;i++)flAB&=s[i]==s[i-1];
	if(flAB)memset(f1,0,sizeof(f1));
	else memset(f,0,sizeof(f));
	head=1,tail=0;
	upd(1,0,0,2,0,0,0);
	while(head<=tail)
	{
		auto _=stk[head++];
		int l=_.l,r=_.r,t=_.t,t1=_.t1,c=_.c,kk=_.k,d=_.d;
		if(l==r+1&&t1==3)
		{
			if(kk==k)
			{
				now=stk[head-1];
				int cnt=0;
				for(int j=head-2;j;j--)
				{
					auto _=stk[j];
					int l=_.l,r=_.r,t=_.t,t1=_.t1,c=_.c,kk=_.k,d=_.d;
					if(l==r+1&&t1==3)continue;
					bool fl=0;
					if(mx[l]<r-l+1)
					{
						int nc=c+!s[l+mx[l]],nk;
						if(!s[l+mx[l]])nk=kk+r-l+1+(t1<2);
						else nk=kk+mx[l];
						fl|=upd1(l+1,r,t,t1,nc,nk,d+1);
						if(fl)
						{
							ans[++cnt]=s[l];
							now=_;
							continue;
						}
					}
					else if(t1!=2&&s[r-l+2]!=t1)
					{
						int nc=c+!t1,nk;
						if(!t1)nk=kk+r-l+2;
						else nk=kk+r-l+1;
						if(r-l+1>0)
						{
							fl|=upd1(l+1,r,t,t1,nc,nk,d+1);
							if(fl)
							{
								ans[++cnt]=s[l];
								now=_;
								continue;
							}
						}
						else
						{
							fl|=upd1(l,r,t,2,nc,nk,d+1);
							if(fl)
							{
								ans[++cnt]=t1;
								now=_;
								continue;
							}
						}
					}
					else
					{
						for(int i=r-l+1+(t1<2);i<=n;i++)
						{
							if(!i)
							{
								int nc=c+s[1],nk=kk+nc;
								fl|=upd1(l,r,t,2,nc,nk,d+1);
								if(t)fl|=upd1(l,r,1,3,nc,nk,d+1);
								if(fl)
								{
									ans[++cnt]=!s[1];
									now=_;
									break;
								}
								continue;
							}
							else if(i<n)
							{
								int nt1=!s[i+1],nc=c+!nt1,nk;
								if(!nt1)nk=kk+r-l+1+(t1<2)+nc*(i+1-(r-l+1+(t1<2)));
								else nk=kk+i+nc*(i+1-(r-l+1+(t1<2)));
								fl|=upd1(2,i,t,nt1,nc,nk,d+1);
								if(fl)
								{
									ans[++cnt]=s[1];
									now=_;
									break;
								}
							}
							else
							{
								int nc=c,nk=kk+n-1+nc*(i-(r-l+1+(t1<2)));
								fl|=upd1(2,i,1,2,nc,nk,d+1);
								if(fl)
								{
									ans[++cnt]=s[1];
									now=_;
									break;
								}
							}
							if(t||i==n)
							{
								int nc=c,nk=kk+min(i,n-1)+nc*(i-(r-l+1+(t1<2)));
								fl|=upd1(2,i,1,3,nc,nk,d+1);
								if(fl)
								{
									ans[++cnt]=s[1];
									now=_;
									break;
								}
							}
						}
					}
				}
				reverse(ans+1,ans+cnt+1);
				for(int i=1;i<=cnt;i++)putchar('0'+ans[i]);
				puts("");
				//assert(chk(cnt));
				return;
			}
			continue;
		}
		if(mx[l]<r-l+1)
		{
			int nc=c+!s[l+mx[l]],nk;
			if(!s[l+mx[l]])nk=kk+r-l+1+(t1<2);
			else nk=kk+mx[l];
			upd(l+1,r,t,t1,nc,nk,d+1);
		}
		else if(t1!=2&&s[r-l+2]!=t1)
		{
			int nc=c+!t1,nk;
			if(!t1)nk=kk+r-l+2;
			else nk=kk+r-l+1;
			if(r-l+1>0)upd(l+1,r,t,t1,nc,nk,d+1);
			else upd(l,r,t,2,nc,nk,d+1);
		}
		else
		{
			for(int i=r-l+1+(t1<2);i<=n;i++)
			{
				if(!i)
				{
					int nc=c+s[1],nk=kk+nc;
					upd(l,r,t,2,nc,nk,d+1);
					if(t)upd(l,r,1,3,nc,nk,d+1);
					continue;
				}
				else if(i<n)
				{
					int nt1=!s[i+1],nc=c+!nt1,nk;
					if(!nt1)nk=kk+r-l+1+(t1<2)+nc*(i+1-(r-l+1+(t1<2)));
					else nk=kk+i+nc*(i+1-(r-l+1+(t1<2)));
					upd(2,i,t,nt1,nc,nk,d+1);
				}
				else
				{
					int nc=c,nk=kk+n-1+nc*(i-(r-l+1+(t1<2)));
					upd(2,i,1,2,nc,nk,d+1);
				}
				if(t||i==n)
				{
					int nc=c,nk=kk+min(i,n-1)+nc*(i-(r-l+1+(t1<2)));
					upd(2,i,1,3,nc,nk,d+1);
				}
			}
		}
	}
	puts("Impossible");
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
	int cid,T;
	cin>>cid>>T;
	while(T--)solve();
}
