#include<bits/stdc++.h>
#include<string>
using namespace std;
#define REP(i,j,k) for(long long i=(j);i<=(k);i++)
#define pb push_back
using pr=pair<long long,long long>;
constexpr long long N=1e5,M=1e5,V=1e18;
constexpr double eps=1e-5;
long long n,m,k;
bool is_int(double x)
{
	return abs(ceil(x)-x)<eps;
}
namespace x_1
{
	string a=" ";
	bool dfs(int d,const int l,const string &x)
	{
		if(d==l+1)
		{
			// if(a.size()<=8) cout<<"stf:"<<a<<"\n"<<flush;
			int ans=0;
			bool f=0;
			REP(i,1,d-n)
			{
				// if(i>a.size())
				// {
				// 	cout<<a<<" "<<i;
				// 	exit(0);
				// }
				if(a.substr(i,n)==x)
				{
					f=1;break;
				}
			}
			if(!f) return 0;
			REP(len,1,d-1)
			{
				REP(i,1,l-len+1)
				{
					if(a.substr(i,len)<x)
					{
						ans++;
						// cout<<"cds:"<<a.substr(i,len)<<"\n";
					}
				}
			}
			if(ans==k)
			{
				cout<<a.substr(1,a.size()-1)<<"\n";
				// REP(len,1,d-1)
				// {
				// 	REP(i,1,l-len+1)
				// 	{
				// 		if(a.substr(i,len)<x)
				// 		{
				// 			cout<<"cds:"<<a.substr(i,len)<<"\n";
				// 		}
				// 	}
				// }
			}
			return ans==k;
		}
		a[d]='0';
		if(dfs(d+1,l,x)) return 1;
		a[d]='1';
		if(dfs(d+1,l,x)) return 1;
		return 0;
	}
}
namespace x_2
{
	long long d[2005],pre[2005],w[2005];
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int t_id,T;
	cin>>t_id>>T;
	if(1<=t_id&&t_id<4)
	{
		while(T--)
		{
			string s;
			cin>>n>>k>>s;
			bool f=0;
			REP(i,n,15)
			{
				x_1::a=" "+string(i,'0');
				if(x_1::dfs(1,i,s))
				{
					f=1;
					break;
				}
			}
			if(!f) cout<<"Imposssible\n";
		}
	}
	else if(4<=t_id&&t_id<7)
	{
		while(T--)
		{
			string s;
			int tot=0;
			cin>>n>>k>>s;
			auto &a=x_2::d,&w=x_2::w,&p=x_2::pre;
			fill_n(a,k+2,0);
			fill_n(w,k+2,INT_MAX);
			fill_n(p,k+2,0);
			REP(i,1,2e3)
			{
				if(i<=n-1) a[i]=i*(i+1)/2;
				else a[i]=(2*i-n+2)*(n-1)/2;
				w[a[i]]=i;p[a[i]]=i;
				++tot;
				if(a[i]>2e3) break;
			}
			// cout<<a[n-1]<<"\n";
			if(k<a[n-1])
			{
				cout<<"Imposssible\n";
				continue;
			} 
			if(n==1)
			{
				if(k==0) cout<<"0\n";
				else cout<<"Imposssible\n";
				continue;
			} 
			REP(i,1,k)
			{
				for(long long j=tot;j>=1;j--)
				{
					if(a[j]>i) continue;
					if(w[i-a[j]]+j+1<w[i])
					{
						w[i]=w[i-a[j]]+j+1;
						p[i]=j;
					} 
				}
			}
			string ans;
			// cout<<w[k]<<"\n";
			// for(int i=2e3;i>2e3-5;i--) cout<<p[i]<<" ";
			// cout<<"\n";
			for(int i=p[k],t=k;;i=p[t])
			{
				ans+=string(i,'0')+"1";
				// cout<<i<<" "<<t<<" "<<p[i]<<"\n";
				t-=a[i];
				if(t==0) break;
				// if(t<1e3) break;
			}
			ans.pop_back();
			cout<<ans<<"\n";
		}
	}
	else if(7<=t_id&&t_id<10)
	{
		while(T--)
		{
			string s;
			int tot=0;
			cin>>n>>k>>s;
			
		}
	}
	return 0;
}
/*

 xxxxx0001

0000000

n + n-1 + n-2 + ... n-(l-2)

l-1

(n+n-(l-2))*(l-1)/2
       (2n-l+2)(l-1)/2 
       n*(n+1)/2


(2n-l+2)(l-1)/2=w
2n+2-l=2*w/(l-1)
2n=2*w/(l-1)+l
n=w/(l-1)+1/2
w/(l-1)+1/2=(2w+l-1)/2(l-1)

1 n
2 
00000000 8 0 7 00 6
1989 1995
(14 8)*7/2
*/