#include<bits/stdc++.h>
#define int long long
using namespace std;
int c,T,n,k;
string Get(int x,int len){
	string res="";
	for(int i=1;i<=len;i++){
		if(x&1) res+="1";
		else res+="0";
		x>>=1; 
	}
	return res;
}
bool Find(string s,string t){
	for(int l=0;l<s.size();l++){
		int r=l+t.size()-1;
		if(r>=s.size()) continue;
		bool flg=1;
		for(int i=l;i<=r;i++) if(s[i]!=t[i-l]) flg=0;
		if(flg) return 1;
	}
	return 0;
}
int query(string s,string t){
	int res=0;
	for(int l=0;l<s.size();l++){
		for(int r=l;r<s.size();r++){
			string q="";
			for(int x=l;x<=r;x++) q+=s[x];
			res+=(q<t);
		}
	}
	return res;
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%lld %lld",&c,&T);
	while(T--){
		scanf("%lld %lld",&n,&k);
		string t;
		cin>>t;
		if(c<=3){
			string ans="";
			for(int len=1;len<=15;len++){
				for(int i=0;i<(1ll<<len);i++){
					string s=Get(i,len);
					if(!Find(s,t)) continue;
					int sum=query(s,t);
					if(sum==k){
						ans=s;
						break;
					}
				}
				if(ans!="") break;
			}
			if(ans!="") cout<<ans<<"\n";
			else cout<<"Impossible\n";
		}
		else if(c<=6){
			string s="";
			for(int len=1;len<=200;len++){
				s+="0";
				if(query(s,t)==k){
					break;
				}
			}
			if(query(s,t)==k) cout<<s<<"\n";
			else cout<<"Impossible\n";
		}
	}
	return 0;
}
