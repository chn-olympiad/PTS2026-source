#include<iostream>
#include<cstring>
using namespace std;
const int N=4005;
int c,t,n,k,w[N],f[N][N];
string s;
bool check(string t){
	int m=t.size(),tot=0;
	for(int i=0;i<m;i++){
		int zdx=0;
		for(int j=i;j<m;j++){
			if(j-i<n){
				if(!zdx&&t[j]<s[j-i]) zdx=-1;
				if(!zdx&&t[j]>s[j-i]) zdx=1;
			}
			if(zdx==-1||(zdx==0&&j-i<n-1)) tot++;
		}
	}
	return tot==k;
}
void solve1(){
	for(int m=n;m<=15;m++){
		for(int st=0;st<(1<<m);st++){
			string t;
			for(int i=0;i<m;i++) t+=(char)('0'+(st>>i&1));
			if(check(t)){
				cout<<t<<'\n';
				return;
			}
		}
	}
	cout<<"Impossible\n";
}
void solve(){
	cin>>n>>k>>s;
	if(c<=3) solve1();
	else cout<<"Impossible\n";
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);
	cin.tie(0),cout.tie(0);
	cin>>c>>t;while(t--) solve();
}
