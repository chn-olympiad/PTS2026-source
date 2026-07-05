#include<bits/stdc++.h>
#define ll long long
#define un unsigned
using namespace std;
const un ll base=19260817;
un ll bs[3005];
struct Hash
{
	un ll hs[3005];
	Hash()
	{
		memset(hs,0,sizeof(hs));	
	}
	un ll get_hs(ll l,ll r)
	{
		return hs[r]-hs[l-1]*bs[r-l+1];
	}
};
ll c,t;
ll n,k;
string s;
ll dp[3005],from[3005];
bool ok[405][5005];
pair<ll,ll>where[405][5005];
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	bs[0]=1;
	for(ll i=1;i<=3000;++i)bs[i]=bs[i-1]*base;
	cin>>c>>t;
	while(t--)
	{
		cin>>n>>k;
		cin>>s;
		if(c<=3)
		{
			s=" "+s;
			Hash ss,now;
			for(ll i=1;i<=n;++i)ss.hs[i]=ss.hs[i-1]*base+s[i];
			bool ok=0;
			for(ll len=n;!ok&&len<=15;++len)
				for(ll i=0;!ok&&i<(1<<len);++i)
				{
					for(ll j=1;j<=len;++j)now.hs[j]=now.hs[j-1]*base+'0'+((i>>(j-1))&1);
					ll tot=0;
					bool ko=1;
					for(ll j=1;j<=len-n+1;++j)ko&=(now.get_hs(j,j+n-1)!=ss.get_hs(1,n));
					if(ko)continue;
					for(ll j=1;j<=len;++j)
					{
						ll up=min(n,len-j+1);
						ll l=1,r=up,res=len+1;
						while(l<=r)
						{
							ll mid=l+r>>1;
							if(now.get_hs(j,j+mid-1)==ss.get_hs(1,mid))l=mid+1;
							else r=mid-1,res=mid;
						}
						if(res==len+1)
						tot+=min(n-1,len-j+1);
						else
						{
							if(s[res]-'0'<((i>>(j+res-2))&1))
							tot+=res-1;
							else
							tot+=len-j+1;
						}
					}
					if(tot==k)
					{
						ok=1;
						for(ll j=1;j<=len;++j)
							cout<<((i>>(j-1))&1);
						cout<<'\n';
						break;
					}
				}
			if(!ok)cout<<"Impossible\n";
		}
		else if(c<=6)
		{
			k-=n*(n+1)/2-1;
			if(k<0||(n==1))
			{
				cout<<"Impossible\n";continue;
			}
			string t=s;
			memset(dp,63,sizeof(dp));
			dp[0]=0;
			for(ll i=0;i<=k;++i)
				for(ll j=1;j<n&&j*(j+1)/2+i<=k;++j)
					if(dp[j*(j+1)/2+i]>dp[i]+1+j)
					dp[j*(j+1)/2+i]=dp[i]+1+j,from[j*(j+1)/2+i]=j;
			ll minn=19260817;
			for(ll i=0;i*(n-1)<=k;++i)minn=min(minn,dp[k-i*(n-1)]+i);
			for(ll i=0;i*(n-1)<=k;++i)
				if(minn==dp[k-i*(n-1)]+i)
				{
					for(ll j=1;j<=i;++j)t+="0";
					ll now=k-i*(n-1);
					while(now)
					{
						t+="1";
						for(ll j=1;j<=from[now];++j)t+="0";
						now=now-(from[now]+1)*from[now]/2;
					}
					cout<<t<<'\n';
					break;
				}
		}
		else if(c<=9)
		{
			memset(ok,0,sizeof(ok));
			ok[0][0]=1;
			for(ll i=1;i<=400;++i)
				for(ll s=0;s<=k;++s)
					if(ok[i-1][s])
					{
						ok[i][s]=1;
						where[i][s]=make_pair(i,0);
						for(ll j=i;j<=400;++j)	
						{
							ll sum=(j-i+1)*(j+i)/2;
							if(sum+s<=k&&j+n<=400)
							{
								ok[j+n][sum+s]=1;
								where[j+n][sum+s]=make_pair(i,j);
							}
							else break;
						}
					}
			bool oko=0;
			for(ll len=n;len<=min(k,n+350);++len)
			{
				ll nk=len*(len+1)/2-k;
				if(nk<=0)continue;
				if(nk>5000)break;
				for(ll j=n+1;j<=len+1;++j)
					if(ok[j][nk])
					{
						string t;
						for(ll i=1;i<=len-j+1;++i)t+="0";
						ll nj=j,kv=nk;
						while(nj)
						{
							if(!where[nj][kv].second)--nj,t+="0";
							else
							{
								for(ll i=where[nj][kv].first;i<nj;++i)t+="1";
								ll nk=(where[nj][kv].second-where[nj][kv].first+1)*(where[nj][kv].second+where[nj][kv].first)/2;
								nj=where[nj][kv].first-1;
								kv-=nk;
								t+="0";
							}
						}
						oko=1;
						for(ll i=0;i<t.size()-1;++i)cout<<t[i];
						cout<<'\n';
						break;
					}
				if(oko)break;
			}
			if(!oko)cout<<"Impossible\n";
			//这个考虑枚举个 len
		}
		else cout<<"Impossible\n";
	}
}//怎么是构造 
//怎么是连着两道构造 
//emm 这个时空不太妙啊  
//祂将解放众生 