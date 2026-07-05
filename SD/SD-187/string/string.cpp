#include<bits/stdc++.h>
#define int long long
#define endl '\n'
#define si signed
#define fst ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
#define fp(s) string sssss=s;freopen((sssss+".in").c_str(),"r",stdin);freopen((sssss+".out").c_str(),"w",stdout);
#define rep(i,x,y) for(int i=x;i<=y;++i)
#define per(i,x,y) for(int i=x;i>=y;--i)
#define inl inline
#define ull ui long long
#define ui unsigned
#define at(x,y) for(auto x:y)
#define lll __int128
#define pb push_back
#define eb emplace_back
#define eush emplace 
#define pii pair<int,int>
#define prr make_pair
#define fi first
#define se second
#define pf push_front
#define pof pop_front
#define pob pop_back
#define INF 1e18
using namespace std;
const int N=2005;
int f[N][2],num[N];
pii lst[N][2];
inl bool check(int a1,int a2,int l1,int l2){
	rep(i,0,l1-l2)
		if(((a1>>i)&((1ll<<l2)-1))==a2) return 1;
	return 0;
}
inl string tos(int a,int l){
	string res=" ";
	rep(i,0,l-1)
		if(a>>i&1) res+='1';
		else res+='0';
	return res;
}
inl bool operator<(string s,string t){
	rep(i,0,(int)min(s.size(),t.size())-1){
		if(s[i]<t[i]) return 1;
		if(s[i]>t[i]) return 0;
	}
	return s.size()<t.size();
}
inl string substrr(string s,int l,int r){
	string ans=" ";
	rep(i,l,r) ans+=s[i];
	return ans;
}
inl int calc(int a1,int a2,int l1,int l2){
	string s1=tos(a1,l1),s2=tos(a2,l2);
	int ans=0;
	rep(l,1,l1)
		rep(r,l,l1)
			if(substrr(s1,l,r)<s2) ++ans;
	return ans;
}
inl void solve(){
	int n,k,sp=0;
	string s;
	bool flag=1;
	cin>>n>>k>>s;
	s=' '+s;
	rep(i,1,n) flag&=s[i]=='0';
	if(flag){
		rep(i,1,min(n-1,k)) num[i]=i*(i+1)>>1;
		rep(i,n,k) num[i]=num[i-1]+n-1;
		rep(i,0,k) f[i][0]=f[i][1]=INF;
		rep(i,0,k) lst[i][0]=lst[i][1]=prr(0,0);
		f[0][0]=0;
		rep(i,1,k)
			rep(j,num[i],k)
				rep(o,0,1)
					if(f[j][o||i>=n]>f[j-num[i]][o]+i+1){
						f[j][o||i>=n]=f[j-num[i]][o]+i+1;
						lst[j][o||i>=n]=prr(i,o);
					}
		if(f[k][1]!=INF){
			int nowi=k,nowo=1;
			while(nowi){
				pii res=lst[nowi][nowo];
				if(nowi!=k) cout<<'1';
				rep(j,1,res.fi) cout<<'0';
				nowi-=num[res.fi];
				nowo=res.se;
			}
			cout<<endl;
		}else cout<<"Impossible"<<endl;
		return;
	}
	per(i,n,1) sp=sp<<1|(s[i]^'0');
	rep(len,n,15)
		rep(i,0,(1ll<<len)-1)
			if(check(i,sp,len,n)&&calc(i,sp,len,n)==k){
				rep(j,1,len)
					if(i>>j-1&1) cout<<1;
					else cout<<0;
				cout<<endl;
				return;
			}
//			else cout<<tos(i,len)<<tos(sp,n)<<' '<<check(i,sp,len,n)<<' '<<calc(i,sp,len,n)<<endl;
	cout<<"Impossible"<<endl;
}
si main(){
	fp("string");
	fst;
	int myddx,t;
	cin>>myddx>>t;
	while(t--) solve();
	return 0;
}
