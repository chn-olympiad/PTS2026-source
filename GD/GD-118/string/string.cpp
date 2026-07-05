#include<bits/stdc++.h>
#define file(NAME)\
	freopen(NAME".in","r",stdin);\
	freopen(NAME".out","w",stdout);
#define ll long long
#define pii pair<int,int>
#define mk make_pair
#define rep(i,x,y) for(int i=x,y_=y;i<=y_;i++)
#define per(i,x,y) for(int i=y,x_=x;i>=x_;i--)
using namespace std;
const int N=205,M=3005,P=998244353;
int n,m,a[N],c[N];
int f[M][N],z;
struct Node {int x,y,v;} fa[M][N],ans;
void upd(int &x,int y) {x=min(x,y);}
string str;
void out(int x,int y)
{
	if(x==m&&y==n-2) return;
	out(fa[x][y].x,fa[x][y].y);
	printf("%d",fa[x][y].v);
}
int main()
{
	file("string");
	int id,T;cin>>id>>T;
	while(T--)
	{
		cin>>n>>m>>str;
		rep(i,1,n) a[i]=str[i-1]-'0';
		if(id<=3)
		{
			int ok=0;
			rep(len,n,15)
			{
				rep(d,0,(1<<len)-1)
				{
					rep(j,1,len) c[j]=(d>>(j-1))&1;
					int fl=0;
					rep(j,1,len-n+1)
					{
						int o=0;
						rep(k,j,j+n-1) if(a[k-j+1]!=c[k]) {o=1;break;}
						if(o==0) {fl=1;break;}
					}
					if(fl==0) continue;
					int s=0;
					rep(i,1,len) rep(j,i,len)
					{
						bool fl=0;
						rep(k,i,min(j,i+n-1))
						{
							if(c[k]<a[k-i+1]) {++s,fl=1;break;}
							if(c[k]>a[k-i+1]) {fl=1;break;}
						}
						if(fl==0&&j-i+1<n) ++s;
					}
					if(s==m)
					{
						rep(i,1,len) printf("%d",c[i]);
						printf("\n");
						ok=1;break;
					}
				}
				if(ok) break;
			}
			if(ok==0) printf("Impossible\n");
			continue;
		}
		if(3<id&&id<=6)
		{
			m-=(n+1)*n/2-1;
			if(m<0||n==1) {cout<<"Impossible\n";continue;}
			memset(f,127,sizeof(f)),f[m][n-2]=0;
			per(i,1,m) per(j,0,n-2)
			{
				if(f[i][j]>=1e9) continue;
				if(i>=j+1&&f[i-(j+1)][min(n-2,j+1)]>f[i][j]+1)
				{
					f[i-(j+1)][min(n-2,j+1)]=f[i][j]+1;
					fa[i-(j+1)][min(n-2,j+1)]={i,j,0};
				}
				if(f[i][0]>f[i][j]+1)
				{
					f[i][0]=f[i][j]+1;
					fa[i][0]={i,j,1};
				}
			}
			z=1e9;
			rep(i,0,n-2) if(f[0][i]<z) z=f[0][i],ans={0,i,0};
			if(z>=1e9) {cout<<"Impossible\n";continue;}
			cout<<str;
			out(ans.x,ans.y);
			cout<<endl;
		}
	}
	return 0;
}
