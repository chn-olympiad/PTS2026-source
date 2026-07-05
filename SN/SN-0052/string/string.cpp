// SN-0052
#include <bits/stdc++.h>
#define int long long
#define pi pair<int,int>
#define fi first
#define se second
#define pb push_back
#define siz(x) (int)(x.size())
#define mem(a,b) memset(a,b,sizeof a)
using namespace std;
const int N=5005,mo=998244353;
int ID,T=1;
int n,k;
string s;
int ch(string t){
	int tt=0,fl=0,m=t.size();
	for(int i=0;i<m;i++){
		for(int j=i;j<m;j++){
			if(t[j]<s[j-i]){
				tt+=m-1-j+1;
				break;
			}
			if(t[j]>s[j-i]){
				break;
			}
			if(j-i+1==n){
				fl=1;
				break;
			}
			tt++;
		}
	}
	return fl&&(tt==k);
}
void sol(){
	cin>>n>>k>>s;
	for(int i=n;i<=15;i++){
		for(int j=0;j<(1<<i);j++){
			string t="";
			for(int l=0;l<i;l++) t+=char('0'+((j>>l)&1));
			if(ch(t)){cout<<t<<endl;return;}
		}
	}
	cout<<"Impossible\n";
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>ID>>T;
	while(T--) sol();
}
