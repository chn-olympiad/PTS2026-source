#include<bits/stdc++.h>

using namespace std;

typedef long long ll;

constexpr ll mod=998244353;
constexpr ll base=31;

int n,k;
string s;
string t;

namespace bf{

bool check(){
//	cout<<"Check "<<t<<"\n";
	
	int n=t.length()-1;
	int m=s.length()-1;
	int cnt=0;
	bool z=0;
	for(int l=1;l<=n;l++){
		bool ls=0;
		bool gr=0;
		for(int r=l;r<=n;r++){
			ls|=(r-l+1<=m&&t[r]<s[r-l+1]&&!gr);
			gr|=(r-l+1<=m&&t[r]>s[r-l+1]&&!ls);
//			cout<<l<<" "<<r<<" "<<ls<<" "<<gr<<"\n";
			if(r-l+1==m&&!ls&&!gr){
//				cout<<l<<" "<<r<<" is"<<"\n";
				z=1;
			}
			if(ls||(!gr&&r-l+1<m)){
				cnt++;
			}
		}
	}
	return (cnt==k)&&z;
}

void solve(){
	t.clear();
	cin>>n>>k;
	cin>>s;
	s=" "+s;
	for(int len=n;len<=15;len++){
		bool havesolve=0;
		t.resize(len+1);
		for(int i=0;i<(1<<len);i++){
			for(int j=1;j<=len;j++){
				if(i&(1<<(j-1))){
					t[j]='1';
				}
				else{
					t[j]='0';
				}
			}
			if(check()){
				for(int j=1;j<=len;j++){
					cout<<t[j];
				}
				cout<<"\n";
				return;
			}
		}
	}
	cout<<"Impossible\n";
	return;
}

}

namespace all0{
	int qz(int v){
		return v*(v+1)/2;
	}
	
	int dp[3005];
	int trans[3005];
	
	void solve(){
		cin>>n>>k;
		cin>>s;
		for(int i=0;i<=3000;i++){
			dp[i]=trans[i]=1e8;
		}
		dp[0]=0;
		for(int i=1;i<=3000;i++){
			for(int j=n-1;j>=1;j--){
				if(i-qz(j)>=0){
					if(dp[i]>dp[i-qz(j)]+j+1){
						dp[i]=dp[i-qz(j)]+j+(i-qz(j)!=0);
						trans[i]=j;
					}
				}
			}
		}
		int answer=1e8;
		int flen=n;
		int nowz=qz(n-1);
		int anslen;
		int ansz;
		while(1){
			nowz+=n-1;
			if(nowz>k){
				break;
			}
			int ableans=flen+dp[k-nowz]+(k-nowz!=0);
			if(ableans<=answer){
				answer=ableans;
				anslen=flen;
				ansz=nowz;
			}
			flen++;
		}
		if(answer==1e8){
			cout<<"Impossible\n";
		}
		else{
			t.clear();
			for(int i=1;i<=anslen;i++){
				t+='0';
			}
			int nowv=k-ansz;
			while(nowv){
				t+='1';
				for(int i=1;i<=trans[nowv];i++){
					t+='0';
				}
				nowv-=qz(trans[nowv]);
			}
			cout<<t<<"\n";
		}
	}
}

signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(nullptr);
	int c,t;
	cin>>c>>t;
	while(t--){
		if(c<=3)
			bf::solve();
		else if(c<=6)
			all0::solve();
	}
}

