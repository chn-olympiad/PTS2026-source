#include<bits/stdc++.h>
#define int long long
#define fi first
#define se second
#define pii pair<int,int>
#define mod 998244353
#define INF 1e18
using namespace std;

int c,t,n,k,a[205];
string s;

int check(int x){
	for(int i=0;i<(1<<x);i++){
		int flag=0;
		for(int j=0;j<=x-n;j++){
			for(int k=1;k<=n;k++){
				int num=((i>>(j+k-1))&1);
				if(num!=a[k])goto nxt;
			}
			flag=1;break;
			nxt:continue;
		}
		if(!flag)continue;
		int ans=0;
		for(int j=0;j<x;j++){
			for(int k=1;j+k-1<x;k++){
				int num=((i>>(j+k-1))&1);
				if(num<a[k]){ans+=x-(j+k-1);break;}
				else if(num==a[k]&&k<n)ans++;
				else break;
			}
		    //cout<<ans<<" ";
		}
		if(ans==k){
		    //cout<<ans<<" ";
			for(int j=0;j<x;j++)cout<<((i>>j)&1);
			cout<<"\n";
			return 1;
		}
	}
	return 0;
}

void solve1(){
	for(int i=n;i<=15;i++){
		if(check(i))return;
	}
	cout<<"Impossible"<<"\n";
}

int f[2005],lst[2005];
void solve2(){
	if(n*(n-1)/2-1>k){
		cout<<"Impossible"<<"\n";return;
	}
	int now=n*(n-1)/2+n-1,ans=n;
	for(int i=1;i<=k;i++){
		f[i]=INF;if(i>=n*(n-1)/2)continue;
		for(int j=1;j*(j+1)/2<=i;j++){
			if(f[i-j*(j+1)/2]+j+1<f[i]){
				f[i]=f[i-j*(j+1)/2]+j+1;lst[i]=j;
			}
		}
		//cout<<f[i]<<" ";
	}
	int minn=INF,pos;
	for(int i=0;now+(n-1)*i<=k;i++){
		int nown=f[k-(now+(n-1)*i)]+n+i;
		if(nown<minn)minn=nown,pos=i;
	}
	//cout<<"\n"<<minn<<" "<<pos<<"\n";
	cout<<s;
	for(int i=1;i<=pos;i++)cout<<0;
	int rst=k-(now+(n-1)*pos);
	while(rst>0){
		cout<<1;for(int i=1;i<=lst[rst];i++)cout<<0;
		rst-=lst[rst]*(lst[rst]+1)/2;
	}
	cout<<"\n";
}
void solve3(){
	
}
void solve4(){
	
}

signed main(){
	ios::sync_with_stdio(false);
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--){
		cin>>n>>k>>s;
		for(int i=1;i<=n;i++)a[i]=s[i-1]-'0';
		if(c<=3)solve1();
		else if(c<=6)solve2();
		//else 
		//if(c<=9)solve3();
		//else if(c<=12)solve4();
	}
}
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
000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001010100
00000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000001000010
*/
