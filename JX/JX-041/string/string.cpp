#include<bits/stdc++.h>
#define int long long
#define double long double
#define endl '\n'
#define pb push_back
#define gc getchar
using namespace std;
const int inf=LLONG_MAX>>1;
int C,T,n,k,p[55],mi,pp;
string s;
bool f;
inline void dfs(const string t,const int now)
{
	if(f||now>15)return;
	int cnt=0,ff=0,m=t.size();
	for(int i=1;i<=m;i++)
		for(int j=0;j+i-1<m;j++)
		{
			cnt+=(t.substr(j,i)<s);
			if(t.substr(j,i)==s)ff=1;
		}
	if(cnt==k&&ff)f=1,cout<<t<<endl;
	if(f)return;
	for(auto xx:{'0','1'})
	{
		dfs(t+xx,now+1);
		if(f)return;
	}
}
inline int get(int k)
{
	int cnt=0;
	for(int i=n-2;i;i--)
		while(k>=i*(i+1)/2)
		{
			cnt+=i+1;
			k-=i*(i+1)/2;
			if(k==0)break;
		}
	return cnt;
}
inline int gett(int x,int k)
{
	return 1;
}
signed main(){
	ios_base::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>C>>T;
	for(int i=1;i<=50;i++)
		p[i]=(i*(i+1)/2);
	while(T--)
	{
		cin>>n>>k>>s,f=0;
		if(C<=3)
		{
			dfs("",1);
			if(!f)cout<<"Impossible\n";
			continue;
		}
		if(4<=C&&C<=6)
		{
			if(n*(n+1)/2>k)cout<<"Impossible\n";
			else{
				int cnt=0;
				int kk=k;
				mi=get(k)+1,pp=k;
				if(k>=(n-1)*n/2)
				{
					cnt+=n-1;
					k-=(n-1)*n/2;
					int xx=get(k)+cnt;
					if(xx<mi)mi=xx,pp=k;
					while(k>=n-1)
					{
						k-=n-1,cnt++;
						int xx=get(k)+cnt;
						if(xx<mi)mi=xx,pp=k;
					}
				}
				k=kk,cnt=0;
				if(k>=(n-1)*n/2&&k!=pp)
				{
					for(int i=1;i<n;i++)cout<<0,cnt++;
					k-=(n-1)*n/2;
					while(k>=n-1&&k!=pp)k-=n-1,cnt++,cout<<0;
					if(k!=0)cout<<1,cnt++;
				}
				for(int i=n-2;i;i--)
					while(k>=i*(i+1)/2)
					{
						for(int j=1;j<=i;j++)cout<<0,cnt++;
						k-=i*(i+1)/2;
						if(k!=0)cout<<1,cnt++;
						else break;
					}
				cout<<endl;
			}
			continue;
		}
		if(7<=C&&C<=9)
		{
			int cnt=0;mi=inf,pp=0;
			for(int i=0;i*(n-1)+(n-1)*n/2<=k;i++)
			{
				int xx=gett(i,k-i*(n-1));
				if(xx<mi)mi=xx,pp=i;
			}
		}
	}
	return 0;
}
//gygygygygygygygy
//200pts please!
//rp+=inf!
