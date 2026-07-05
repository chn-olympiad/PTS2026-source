#include<bits/stdc++.h>
using namespace std;

const int N=2005;
int n,k;
string s;

bool chk(string t){
	int cnt=0;
	for(int i=0;i<t.size();i++){
		string h="";
		for(int j=i;j<t.size();j++){
			h+=t[j];
			if(h<s) cnt++;
		}
	}
	return cnt==k;
}

void solve(){
	cin>>n>>k>>s;
	for(int i=n;i<=15;i++){
		for(int j=0;j<(1<<i);j++){
			string t="";
			for(int l=0;l<i;l++){
				t+='0'+(j>>l&1);
			}
			bool fg=0;
			for(int l=0;l<=t.size()-n;l++){
				if(t.substr(l,n)==s) fg=1;
			}
			if(fg){
				if(chk(t)){
					cout<<t<<endl;
					return;
				}
			}
		}
	}
	cout<<"Impossible"<<endl;
}

int dp[N],can[N];
map<int,int> mp;

void solve2(){
	cin>>n>>k>>s;
	string t=s;mp.clear();
	memset(dp,0x3f,sizeof dp);
	for(int i=1;i<=N-5;i++){
		if(i<n) can[i]=can[i-1]+i;
		else can[i]=can[i-1]+n-1;
		if(can[i]>k) break;
		mp[can[i]]=i;
		if(i>=n) dp[can[i]]=i;
	}
	dp[0]=0;
	for(int i=can[n]+1;i<=k;i++){
		for(int j=1;j<i;j++){
			if(mp[j]) dp[i]=min(dp[i],dp[i-j]+mp[j]+1);
		}
	}
	if(dp[k]>1e9) cout<<"Impossible"<<endl;
	else{
		int i=k;
		while(i){
			if(mp[i]){
				for(int l=1;l<=mp[i];l++) cout<<0;
				cout<<endl;
				return;
			}
			for(int j=1;j<=i;j++){
				if(mp[j]&&dp[i]==dp[i-j]+mp[j]+1){
					i=i-j;
					for(int i=1;i<=mp[j];i++) cout<<0;
					cout<<1;
					break;
				}
			}
		}
	}
}

int xs1[N],xs2[N],g[N];
int f[N][2];
int l1[N][2],l2[N][2];

void calc(int x,int y,int z,int w,int v){
	if(f[x][y]>z){
		f[x][y]=z;
		l1[x][y]=w;
		l2[x][y]=v;
	}
}

void solve3(){
	cin>>n>>k>>s;g[0]=1;
	for(int i=1;i<=N-5;i++){
		f[i][0]=f[i][1]=0;
		if(i>=n) xs1[i]=xs1[i-1]+n;
		else xs1[i]=0;
		if(i<n) xs2[i]=xs2[i-1]+i-1,g[i]=g[i-1]+1;
		else xs2[i]=xs2[i-1],g[i]=g[i-1];
	}
	memset(f,0x3f,sizeof f);
	f[0][0]=0;
	for(int i=0;i<k;i++){
		for(int j=0;j<=N-5;j++){
			int gx=xs1[j]+xs2[j]+g[j]*i;
			if(i+gx>k) continue;
			if(gx<n) calc(i+gx,0,f[i][0]+j+1,i,0),calc(i+gx,1,f[i][1]+j+1,i,1);
			else{
				int dudu=min(f[i][0],f[i][1])+j+1;
				int k=0;
				if(f[i][0]>f[i][1]) k=1;
				calc(i+gx,0,dudu,i,k),calc(i+gx,1,dudu,i,k);
			}
		}
	}
	if(f[k][1]>1e9) cout<<"Impossible"<<endl;
	else{
		int x=k,y=1;
		while(x&&y){
			int cnt=x-l1[x][y]-1;y=l2[x][y];
			cout<<0;
			for(int i=1;i<=cnt;i++) cout<<1;
			x=l1[x][y];
		}
		cout<<endl;
	}
}

signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0),cin.tie(0);
	int _,T;cin>>_>>T;
	if(1<=_&&_<=3) while(T--) solve();
	else if(4<=_&&_<=6) while(T--) solve2();
	else while(T--) solve3();
	return 0;
}