#include <bits/stdc++.h>
using namespace std;
#define FOR(i,a,b) for(auto i=(a);i<=(b);i++)
#define REP(i,a,b) for(auto i=(a);i>=(b);i--)
#define FORK(i,a,b,k) for(auto i=(a);i<=(b);i+=(k))
#define REPK(i,a,b,k) for(auto i=(a);i>=(b);i-=(k))
typedef long long ll;
typedef pair<int,int> pii;
typedef vector<int> vi;
#define mkpr make_pair
#define mktp make_tuple
#define fi first
#define se second
#define eb emplace_back
#define pb push_back
#define pc putchar
#define gc getchar()
#define pln pc(10);
template<class T>
T gcd(T a,T b){
	return !b?a:gcd(b,a%b);
}
template<class T>
T lcm(T a,T b){
	return a/gcd(a,b)*b;
}
template<class T>
void ckmx(T& a,T b){
	a=max(a,b);
}
template<class T>
void ckmn(T& a,T b){
	a=min(a,b);
}
template<class T>
void read(T& x){
	x=0;
	int f=1;
	char ch=gc;
	while(!isdigit(ch)){
		if(ch=='-')f=-1;
		ch=gc;
	}
	while(isdigit(ch)){
		x=(x<<1)+(x<<3)+(ch^48);
		ch=gc;
	}
	x*=f;
}
void io(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
}
const int maxn=205;
int n,k;
string s;
bool isless(string& s,string& t){
	for(int i=0;i<min(s.size(),t.size());i++){
		if(s[i]!=t[i])return s[i]<t[i];
	}
	return s.size()<t.size();
}
int chk(string t){
	if(t.find(s)==string::npos)return 0;
	int cnt=0;
	for(int i=0;i<t.size();i++){
		string tmp="";
		FOR(j,i,t.size()-1){
			tmp+=t[j];
			if(isless(tmp,s)){
				cnt++;
			}
		}
	}
	return cnt;
}
string ans;
void dfs(string t){
	if(chk(t)==k){
		if(ans.empty()||t.size()<ans.size()){
			ans=t;
		}
		return;
	}
	if(t.size()==15)return;
	dfs(t+'0');
	dfs(t+'1');
}
void solve(int testid){
	cin>>n>>k;
	cin>>s;
	if(testid>3){
		ans=s;
		ll tot=ll(1+ans.size())*ll(ans.size())/2-1;
		while(tot<k){
			ans.pb('0');
			tot=chk(ans);
			if(tot>k){
				ans.pop_back();
				ans.pb('1');
				tot=chk(ans);
			}
		}
		if(tot==k){
			cout<<ans<<'\n';
		}else{
			cout<<"Impossible\n";
		}
		return;
	}
	dfs("");
	if(ans.empty()){
		cout<<"Impossible\n";
		return;
	}
	cout<<ans<<'\n';
	ans="";
}
int main(){
	io();
	ios::sync_with_stdio(false);
	cin.tie(0);
	int c;
	int T=1;
	cin>>c>>T;
	FOR(_,1,T){
		solve(c);
	}
	return 0;
}

