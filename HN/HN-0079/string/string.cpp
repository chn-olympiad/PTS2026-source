#include<bits/stdc++.h>
#define eps 1e-7
#define inf 0x3f3f3f3f
#define INF 0x3f3f3f3f3f3f3f3f
using namespace std;
typedef long double LD;
typedef long long LL;
typedef unsigned long long ULL;
typedef pair<int,int> pii;
#define fi first
#define se second
#define MOD 998244353
#define MAXN 300005
int C,n,k;
char s[205];
namespace Sub1{
	char t[25];
	void work(){
		for(int l=n;l<=15;l++)
		for(int S=0;S<(1<<l);S++){
			for(int i=0;i<l;i++)t[i+1]='0'+((S>>i)&1);
			bool fl=0;
			for(int i=1;i<=l-n+1;i++){
				bool bl=1;
				for(int j=i;j<=i+n-1;j++)
					if(s[j-i+1]!=t[j])
						{bl=0;break;}
				if(bl){fl=1;break;}
			}
			if(!fl)continue;
			int cnt=0;
			for(int i=1;i<=l;i++){
				bool bl=1;
				for(int j=i;j<=l;j++){
					if(bl&&j-i+1<=n&&t[j]>s[j-i+1])break;
					if(t[j]<s[j-i+1])bl=0;
					if(bl&&j-i+1==n)break;
					cnt++;
				}
			}
			if(cnt==k){
				for(int i=1;i<=l;i++)cout<<t[i];
				puts("");
				return;
			}
		}
		puts("Impossible");
	}
}
namespace Sub2{
	int f[3005];
	void work(){
		if(n*(n+1)/2-1>k)
			return puts("Impossible"),void();
		for(int i=1;i<=n;i++)cout<<'0';
		k-=n*(n+1)/2-1;
		f[0]=0;
		for(int i=1;i<=k;i++)f[i]=inf;
		for(int i=1;i<=min(19,n-1);i++){
			int v=i*(i+1)/2;
			for(int j=v;j<=k;j++)
				f[j]=min(f[j],f[j-v]+i+1);
		}
		for(int j=n-1;j<=k;j++)
			f[j]=min(f[j],f[j-(n-1)]+1);
		bool bl=1;
		while(k){
			if(bl&&f[k]==f[k-(n-1)]+1)cout<<'0',k-=n-1;
			else{
				bl=0;
				for(int i=min(19,n-1);i>=1;i--){
					int v=i*(i+1)/2;
					if(v>k)continue;
					if(f[k]==f[k-v]+i+1){
						cout<<'1';
						for(int j=1;j<=i;j++)cout<<'0';
						k-=v;
					}
				}
			}
		}
		cout<<'\n';
	}
}
void work(){
	;
}
void solve(){
	cin>>n>>k;
	for(int i=1;i<=n;i++)cin>>s[i];
	if(1<=C&&C<=3)return Sub1::work();
	else if(4<=C&&C<=6)return Sub2::work();
	else //work();
		Sub1::work();
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int T;cin>>C>>T;
	while(T--)solve();

	return 0;
}