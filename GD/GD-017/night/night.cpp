#include <iostream>
#include <algorithm> 
#include <cstdio>
#include <vector>
#include <cstring>

using namespace std;

namespace Exber
{

const int S=250;

int to[S][S][2];
int n,m,a[S*2],b[S*2];
int g[S][S];
int sm[S];
bool fl[S];
int hed,til,tmp[S*2];

inline void out(int i,int j,int x,bool frev)
{
	vector<int> tmp;
	while(i>1)
	{
		int w=to[i][j][x];
		tmp.push_back(w);
		if(w==1) i=i-1,j=j-2;
		else i=i-1,j=j+1;
	}
	for(int x:tmp) cout<<(frev?x:3-x)<<' ';
}

inline bool doit1(bool frev)
{
	for(int i=1;i<=n;i++) sm[i]=sm[i-1]^a[i];
	if(m==2)
	{
		for(int i=1;i<=n;i++)
		{
			if(a[i]==b[1])
			{
				if(to[n-1][n-i][1]!=0)
				{
					cout<<"Yes\n";
					out(n-1,n-i,1,frev);
					cout<<'\n';
					return true;
				}
			}
			if(a[i]==b[2])
			{
				if(to[n-1][n-i][0]!=0)
				{
					cout<<"Yes\n";
					out(n-1,n-i,0,frev);
					cout<<'\n';
					return true;
				}
			}
		}
		return false;
	}
	for(int l=1;l<=n-(m-1)+1;l++)
	{
		bool f=true;
		for(int i=1;i<=m-1&&f;i++) f&=a[l+i-1]==b[i];
		int p=n-(l+(m-1)-1);
		if(f&&(sm[l-1]^sm[n]^sm[l+(m-1)-1])==b[m]&&to[n-(m-1)][p][1]!=0)
		{
			cout<<"Yes\n";
			out(n-(m-1),p,1,frev);
			cout<<'\n';
			return true;
		}
	}
	for(int i=1;i<=n;i++) fl[i]=false;
	for(int i=1;i<=n-(m-2)+1;i++)
	{
		int rb=2;
		while(rb<m-1&&a[i+rb-2]==b[rb]) rb++;
		fl[i]=(rb==m-1);
	}
	for(int l=0;l<=n-1;l++)
		for(int r=l+1;r<=n-1;r++)
		{
			if(!fl[r+1]) continue;
			if((r-l)%3!=2||(sm[r]^sm[l])!=b[1]) continue;
			int lm=n-(r-l)-(m-2),p=n-(r+1+(m-2)-1);
			if(to[lm][p][1]==0) continue;
			cout<<"Yes\n";
			out(lm,p,1,frev);
			out(r-l,0,0,frev);
			cout<<'\n';
			return true;
		}
	return false;
}

inline bool doit(bool frev)
{
	for(int i=1;i<=n;i++) sm[i]=sm[i-1]^a[i];
	if(m==2)
	{
		for(int l=1;l<=n;l++)
			for(int r=l;r<=n;r++)
			{
				if(l==1&&r==n) continue;
				if((sm[r]^sm[l-1])!=b[1]||(sm[l-1]^sm[n]^sm[r])!=b[2]) continue;
				int l1=r-l+1,l2=n-l1,p=n-r;
				if(l1%3==0) continue;
				if(l1%3==2)
				{
					if(to[l2][p][0]!=0)
					{
						cout<<"Yes\n";
						out(l2,p,0,frev);
						out(l1,l1,0,frev);
						cout<<'\n';
						return true;
					}
				}
				else
				{
					if(to[l2][p][1]!=0)
					{
						cout<<"Yes\n";
						out(l2,p,1,frev);
						out(l1,0,0,frev);
						cout<<'\n';
						return true;
					}
				}
			}
		return false;
	}
	for(int r=1;r<=n;r++)
	{
		vector<int> pot;
		pot.push_back(r);
		int lst=r,k=m+1;
		for(int i=r-1;i>=1;i--)
			if((lst-i)%3==2&&(sm[lst-1]^sm[i-1])==b[k-1])
				pot.push_back(i),lst=i,k--;
		for(int i=1;i<=m;i++)
		{
			if(r+i-1>n||a[r+i-1]!=b[i]) break;
		}
	}
	for(int l=0;l<=n-1;l++)
	{
		vector<int> pot;
		pot.push_back(l);
		int lst=l,k=0;
		for(int j=l+1;j<=n&&k<m-1;j++)
			if((j-lst)%3==2&&(sm[j]^sm[lst])==b[k+1])
				pot.push_back(j),lst=j,k++;
		if(k<m-1) continue;
		int lm=n-lst+l,p=n-lst;
		if(lm%3==0||(sm[l]^sm[n]^sm[lst])!=b[m]) continue;
		if(to[lm][p][0]==0) continue;
		cout<<"Yes\n";
		out(lm,p,0,frev);
		reverse(pot.begin(),pot.end());
		for(int i=0;i+1<pot.size();i++) out(pot[i]-pot[i+1],1,0,frev);
		cout<<'\n';
		return true;
	}
	return false;
}

inline void slove()
{
	cin>>n>>m;
	for(int i=1;i<=n;i++) cin>>a[i];
	for(int i=1;i<=m;i++) cin>>b[i];
	if(n<=16)
	{
		for(int st=0;st<(1<<(n-m));st++)
		{
			hed=n+1,til=n*2;
			for(int i=1;i<=n;i++) tmp[hed+i-1]=a[i];
			for(int i=0;i<n-m;i++)
			{
				if(st>>i&1)
				{
					int x=tmp[til]^tmp[til-1];
					tmp[--hed]=x;
					til-=2;
				}
				else
				{
					int x=tmp[hed]^tmp[hed+1];
					tmp[++til]=x;
					hed+=2;
				}
			}
			bool f=true;
			for(int i=1;i<=m&&f;i++) f&=(tmp[hed+i-1]==b[i]);
			if(f)
			{
				cout<<"Yes\n";
				for(int i=0;i<n-m;i++) cout<<(st>>i&1)+1<<' ';
				cout<<'\n';
				return; 
			}
		}
		cout<<"No\n";
		return;
	}
	if(m==1)
	{
		int sm=0;
		for(int i=1;i<=n;i++) sm^=a[i];
		for(int i=1;i<=m;i++) sm^=b[i];
		if(sm==0)
		{
			cout<<"Yes\n";
			for(int i=1;i<=n-m;i++) cout<<1<<' ';
			cout<<'\n';
		}
		else cout<<"No\n";
		return;
	}
	if(doit1(false)) return;
	reverse(a+1,a+n+1),reverse(b+1,b+m+1);
	if(doit1(true)) return;
	reverse(a+1,a+n+1),reverse(b+1,b+m+1);
	if(doit(false)) return;
	reverse(a+1,a+n+1),reverse(b+1,b+m+1);
	if(doit(true)) return;
	reverse(a+1,a+n+1),reverse(b+1,b+m+1);
	cout<<"No\n"; 
}

int main()
{
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
	to[1][0][0]=to[1][1][1]=-1;
	for(int i=2;i<=S-3;i++)
		for(int j=0;j<=i;j++)
			for(int x:{0,1})
			{
				if(j>=2&&to[i-1][j-2][x]!=0) to[i][j][x]=1;
				if(j<=i-2&&to[i-1][j+1][x]!=0) to[i][j][x]=2;
			}
	ios::sync_with_stdio(false),cin.tie(0),cout.tie(0);
	int c,T;
	cin>>c>>T;
	while(T-->0) slove();
	return 0;
}

}

int main(){return Exber::main();}
