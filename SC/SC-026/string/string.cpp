#include<bits/stdc++.h>
#define pb emplace_back
#define pii pair<int,int> 
#define fi first
#define se second
using namespace std;
const int inf=0x1f1f1f1f;
int c,T,F[3005];vector<string> P[16];
pair<int,pii> dp[3005][3005];
void init(){
	P[0].pb("");
	for(int i=1;i<=15;++i)
		for(string v:P[i-1])
			P[i].pb((v+"0")),
			P[i].pb((v+"1"));
}
inline pii cmp(string &s,string &t){
	int len=min(s.length(),t.length());
	int cnt=0;
	for(int i=0;i<len;++i)if(s[i]!=t[i]){
		if(s[i]<t[i])cnt=s.length();
		return make_pair(cnt,0);
	}
	else cnt+=(i<(int)t.length()-1);
	return make_pair(cnt,s.length()>=t.length());
}
void print(int x,int k,bool flag=0){
	if(x==0&&k==0)return ;
	int px,pk;tie(px,pk)=dp[x][k].se;
	if(dp[x][k].fi==dp[px][pk].fi)return print(px,pk,flag);
	print(px,pk,1);
	for(int i=1;i<dp[x][k].fi-dp[px][pk].fi;++i)cout<<'0';
	if(flag)cout<<'1';
}
void Mysolve(){
	int n,k;string s;
	cin>>n>>k>>s;
	if(c<=3){
		for(int len=n;len<16;++len){
			for(string &v:P[len]){
				bool flag=0;
				int cnt=0;
				for(int l=0;l<len;++l){
					string p="";
					for(int i=l;i<len;++i)p+=v[i];
					int k1,k2;tie(k1,k2)=cmp(p,s);
					flag|=k2;cnt+=k1;
				}					
				if(flag&&cnt==k)
					return cout<<v<<'\n',void();
			}
		}
		cout<<"Impossible\n";
		return ;
	}
	if(c<=6){
		memset(F,0x1f,sizeof F);
		int p=0;
		do{
			F[++p]=0;
			for(int i=1;i<=min(p,n-1);++i)
				F[p]+=p-i+1;
		}while(F[p]<=k);
		--p;
		for(int i=0;i<=k;++i)dp[0][i]={inf,make_pair(0,0)};
		for(int i=n;i<=p;++i)dp[0][F[i]]={i+1,make_pair(0,0)};
		for(int x=1;x<=p;++x){
			for(int i=0;i<=k;++i){
				dp[x][i]={dp[x-1][i].fi,make_pair(x-1,i)};
				if(i-F[x]>=0)dp[x][i]=min(dp[x][i],make_pair(dp[x][i-F[x]].fi+x+1,make_pair(x,i-F[x])));
			}
		}
		if(dp[p][k].fi>=inf){
			cout<<"Impossible\n";
			return ;
		}
		dp[0][0].fi=0;
		print(p,k);
		cout<<'\n';
		return ;
	}
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	init();
	ios::sync_with_stdio(0),cin.tie(0),cout.tie(0);
	cin>>c>>T;while(T--)Mysolve();
	return 0;
}