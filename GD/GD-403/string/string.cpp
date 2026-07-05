#include<bits/stdc++.h>
#define int long long
#define pr pair<int,int>
#define fi first
#define se second
#define endl '\n'
using namespace std;
const int N=3005;
int c,t,n,k,w[N],f[N][N],p[N][N];
string s;
inline bool check(int len,int S){
	string t;
	for(int i=0;i<len;i++)t+=char(bool(S&(1ll<<i))+48);
	if(t.find(s)==string::npos)return 0;
	int w=0;
	for(int i=0;i<len;i++){
		for(int j=1;j<=len-i;j++){
			string z=t.substr(i,j);
			if(z<s)++w;
			if(w>k)return 0;
		}
	}
	if(w==k)cout<<t<<'\n';
	return w==k;
}
inline void bf(){
	for(int len=n;len<=15;len++){
		for(int j=0;j<(1ll<<len);j++){
			if(check(len,j)){
				return;
			}
		}
	}
	cout<<"Impossible\n";
}
inline void bf2(){
	for(int i=1;i<=2000;i++){
		int z=0;
		for(int j=1;j<n;j++){
			z+=max(0ll,i-j+1);
		}
		w[i]=z;
	}
	if(k<w[n]){
		cout<<"Impossible\n";
		return;
	}
	for(int i=0;i<=2000;i++){
		for(int j=0;j<=2000;j++)f[i][j]=0x3f3f3f3f3f3f3f3f,p[i][j]=0;
	}
	f[0][0]=0;
	for(int i=1;i<=2000;i++){
		for(int j=0;j<=k;j++)f[i][j]=f[i-1][j];
		for(int j=0;j<=k;j++)p[i][j]=p[i-1][j];
		if(!w[i])continue;
		for(int j=w[i];j<=k;j++){
			int u=f[i][j-w[i]]+i+1;
			if(u<f[i][j]){
				f[i][j]=u;
				p[i][j]=i;
			}
		}
	}
	if(f[2000][k]!=0x3f3f3f3f3f3f3f3f){
		int x=2000,y=k,z=0x3f3f3f3f3f3f3f3f,s=0;
		for(int i=2000;i>=n;i--){
			if(y>=w[i]){
				int h=f[2000][y-w[i]];
				if(h+i+1<=z){
					z=h+i+1;
					s=i;
				}
			}
		}
		if(!s){
			cout<<"Impossible\n";
			return;
		}
		for(int i=1;i<=s;i++)cout<<0;
		if(y-w[s])cout<<1;
		y-=w[s];
		while(x>1){
			int pp=p[x][y];
			for(int i=1;i<=pp;i++)cout<<0;
			if(y-w[pp])cout<<1;
			y-=w[pp];
			x=pp;
		}
		cout<<'\n';
	}else cout<<"Impossible\n";
}
inline void solve(){
	cin>>n>>k>>s;
	if(c>=0&&c<=3)bf();
	else if(c>=4&&c<=6)bf2();
}
signed main(){
#ifndef XYZ
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
#endif
	ios::sync_with_stdio(0);
	cin.tie(0);
	cout.tie(0);
	cin>>c>>t;
	while(t--)solve();
	return 0;
}
