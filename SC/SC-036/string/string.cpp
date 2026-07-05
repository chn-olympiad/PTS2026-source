#include<bits/stdc++.h>
#define IPS "Impossible"
using namespace std;
using ll=long long;
const int N=5005;
bool Mst;
int sub;
int n,k;
string s;
namespace Sub1{
	string ans,res;
	inline bool ch(){
		bool exi=0;
		int cnt=0;
		int sz=ans.length();
		for(int i=0;i<sz;i++){
			string cur;
			for(int j=i;j<sz;j++){
				cur+=ans[j];
				if(cur==s)exi=1;
				if(cur<s)cnt++;
			}
		}
		if(cnt==k&&exi){
			return 1;
		}
		return 0;
	}
	bool fl;
	void dfs(int t){
		if(fl)return ;
		if(ch()){
			res=ans;
			fl=1;
			return ;
		}
		if(t>15){
			return ;
		}
		for(int i=0;i<2;i++){
			ans+=i+'0';
			dfs(t+1);
			ans.pop_back();
		}
	}
	void solve(){
		fl=0;
		ans="";
		dfs(1);
		if(!fl)cout<<IPS<<"\n";
		else cout<<res<<"\n";
	}
};
namespace Sub2{
	int f[N],g[N];
	int pre[N];
	void solve(){
		for(int i=1;i<=k*2;i++){
			g[i]=1e9;
		}
		int pk=0;
		for(int i=1;f[i-1]<=k;i++){
			f[i]=0;
			pk=i;
			for(int j=1;j<=i;j++){
				f[i]+=min(n-1,i-j+1);
			}
			g[f[i]]=i;
			pre[f[i]]=i;
		}
		g[0]=0;
		for(int i=1;i<=k;i++){
			for(int j=1;j<=pk&&f[j]<=i;j++){
				if(g[i-f[j]]+1+j<g[i]){
					g[i]=g[i-f[j]]+1+j;
					pre[i]=j;
				}
			}
		}
		int x=k;
		string ans;
		while(x){
			for(int j=1;j<=pre[x];j++)ans+='0';
			x-=f[pre[x]];
			if(!x)break;
			ans+='1';
		}
		reverse(ans.begin(),ans.end());
		cout<<ans<<"\n";
	}
}
inline bool chfir(){
	int all=0;
	for(int i=0;i<n;i++){
		string pt;
		for(int j=i;j<n;j++){
			pt+=s[j];
			if(pt<s)all++;
		}
	}
	if(all>k)return 0;
	return 1;
}
namespace Sub3{
	string now;
	string ans;
	bool fir;
	void ch(){
		int res=0;
		int len=now.length();
		for(int i=0;i<len;i++){
			bool fl=0;
			for(int j=i;j<len;j++){
				if(j-i==n){
					if(fl)res+=len-j;
					break;
				}
				if(now[j]>s[j-i])break;
				if(now[j]<s[j-i]){
					res+=len-j;
					break;
				}
				if(j-i!=n-1)res++;
			}
		}
		if(res==k){
			ans=now;
			fir=0;
		}
	}
	void dfs2(int t){
		if(!fir&&now.length()>=ans.length())return ;
		ch();
		if(t>11){
			return ;
		}
		now+='0';
		dfs2(t+1);
		now.pop_back();
		now+='1';
		dfs2(t+1);
		now.pop_back();
	}
	int p1,p2;
	void ch2(){
		int res=0;
		string pnow=now;
		for(int i=1;i<=p1;i++){
			pnow+='0';
		}
		pnow+=s;
		for(int j=1;j<=p2;j++){
			pnow+='0';
		}
		int len=pnow.length();
		for(int i=0;i<len;i++){
			bool fl=0;
			for(int j=i;j<len;j++){
				if(j-i==n){
					if(fl)res+=len-j;
					break;
				}
				if(pnow[j]>s[j-i])break;
				if(pnow[j]<s[j-i]){
					res+=len-j;
					break;
				}
				if(j-i!=n-1)res++;
			}
		}
		if(res==k){
			ans=pnow;
			fir=0;
		}
	}
	void dfs3(int t){
		if(!fir&&now.length()+p1+n+p2>=ans.length())return ;
		ch2();
		if(t>7){
			return ;
		}
		now+='0';
		dfs3(t+1);
		now.pop_back();
		now+='1';
		dfs3(t+1);
		now.pop_back();
	}
	void solve(){
		fir=1;
		ans="";
		for(int i=0;1ll*i*(i+1)/2<=k||i<=100;i++){
			now="";
			for(int j=1;j<=i;j++)now+='0';
			now+=s;
			dfs2(1);
		}
		for(int i=0;1ll*i*(i+1)/2<=k||i<=100;i++){
			now="";
			for(int j=1;j<=i;j++)now+='0';
			now+='1';
			now+=s;
			dfs2(1);
		}
		for(int j=0;j<=3;j++){
			for(int i=0;1ll*i*(i+1)/2<=k||(i<=50);i++){
				p1=i,p2=j;
				now="";
				dfs3(1);
			}
		}
		if(ans=="")cout<<IPS<<"\n";
		else cout<<ans<<"\n";
	}
}
void solve(){
	cin>>n>>k;
	cin>>s;
	if(!chfir()){
		cout<<IPS<<"\n";
		return ;
	}
	if(n==1&&s[0]=='0'){
		cout<<IPS<<"\n";
		return ;
	}
//	if(sub==1){
//		Sub1::solve();
//		return ;
//	}
	bool fl=1;
	for(int i=0;i<n;i++){
		if(s[i]!='0')fl=0;
	}
	if(fl){
		Sub2::solve();
		return ;
	}
	Sub3::solve();
}
bool Med;
int main(){
	cerr<<(&Mst-&Med)/1024.0/1024.0<<"JJ\n";
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int T;
	cin>>sub>>T;
	while(T--)solve();
	return 0;
}
