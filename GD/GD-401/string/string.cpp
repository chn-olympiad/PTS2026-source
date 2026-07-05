#include<bits/stdc++.h>
using namespace std;
using ll=long long;using ull=unsigned long long;using uint=unsigned int;

inline ull lowmask(int x){
	return -1ull>>(63-x);
}

constexpr int N=5e2+9;
int n,k;

int sti(string s){
	assert(s.size());
	int cur=1,res=0;
	for(int i=s.size()-1;~i;i--){
		if(s[i]=='1') res|=cur;
		cur<<=1;
	}
	return res;
}

string its(int x,int len){
	string res;
	for(int i=1<<len-1;i;i>>=1) res+='0'+bool(x&i);
	return res;
}

inline string cut(string s,int l,int r){
	return s.substr(l,r-l+1);
}

bool check(string s,string t){
	if(t.find(s)==t.npos) return 0;
	int res=0;
	for(int i=0;i<t.size();i++){
		for(int j=i;j<t.size();j++){
			res+=cut(t,i,j)<s;
			if(res>k) return 0;
		}
	}
	return res==k;
}

string s;

void solve(){
	cin>>n>>k>>s;
	for(int len=1;len<=15;len++){
		for(int i=0;i<1<<len;i++){
			string t=its(i,len);
			if(!check(s,t)) continue;
			cout<<t<<'\n';
			return;
		}
	}
	cout<<"Impossible\n";
}

signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin.tie(0)->sync_with_stdio(0);
//	k=20;
//	cout<<check("1100","001100");
//	return 0;
	int c,t;
	cin>>c>>t;
	while(t--) solve();
//	n=4,s="111";
//	for(k=0;k<=30;k++){
//		cout<<n<<' '<<k<<' '<<s<<'\n';
//		solve();
//	}
//	return 0;
}

/*
3 1 
110
*/

/*
0 5
1 1
1
1 1
0
3 9
101
4 17
1100
4 20
1100
*/
