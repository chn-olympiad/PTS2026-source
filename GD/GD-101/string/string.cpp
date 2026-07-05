#include <bits/stdc++.h>
using namespace std;

int c,t;
int n,k;
int s[3057];
bitset<3057> bs[3057][207][2];
int nxt[3057],f[3057];
int p[3057][2],h[3057][2];
string ans;
void print(int i,int j,int v,int k){
	//cout<<i<<" "<<j<<" "<<v<<" "<<k<<endl;
	if(i==0) return;
	if(k<0) return;
	if(j==n&&v&&bs[i][j][0][k]){
		print(i,j,0,k);
		return;
	}
	for(int c=0;c<2;c++){
		int P=p[j][c],H=h[j][c];
		//cout<<i<<" "<<j<<" "<<c<<"!"<<H<<endl;
		//cout<<ans<<endl;
		if(k>=H*i+f[j]&&bs[i-1][P][v][k-H*i-f[j]]){
			ans=ans+(char)(c+'0');
			print(i-1,P,v,k-H*i-f[j]);
			return;
		}
	}
}
void subt(){
	cin>>n>>k;
	int K=k+7;
	char ch;
	for(int i=1;i<=n;i++){
		cin>>ch;
		s[i]=ch-'0';
	}
	s[n+1]=-1;
	for(int i=1;i<=n;i++){
		int j=nxt[i-1];
		while(j>0&&s[j+1]!=s[i]) j=nxt[j]; 
		if(s[j+1]==s[i]) nxt[i]=j+1;
		else nxt[i]=0;
		if(i==1) nxt[i]=0;
		f[i]=f[nxt[i]]+1;
	//	cout<<f[i]<<"???"<<endl;
	}
	for(int i=0;i<=n;i++){
		for(int c=0;c<2;c++){
			int j=i,cnt=0;
			while(j>0){
				if(c<s[j+1]) cnt++;
				j=nxt[j];
			}
			if(c<s[1]) cnt++; 
			h[i][c]=cnt;
			j=i;
			while(j>0&&s[j+1]!=c) j=nxt[j]; 
			if(s[j+1]==c) p[i][c]=j+1;
			else p[i][c]=0;
			//cout<<i<<" "<<c<<"??"<<h[i][c]<<" "<<p[i][c]<<endl;
		}
	}
	f[n]--;
	for(int j=0;j<=n;j++) for(int v=0;v<2;v++) bs[0][j][v].reset();
	for(int i=0;i<=n;i++){
		if(f[i]<=k) bs[0][i][0].set(f[i]);
	}
	bs[0][n][1].set(f[n]);
	for(int i=0;i<K;i++){
		for(int j=0;j<=n;j++) for(int v=0;v<2;v++) bs[i+1][j][v].reset();
		if(bs[i][0][1][k]){
			ans="";
			print(i,0,1,k);
			cout<<ans<<endl;
			return;
		}
		//for(int j=0;j<=n;j++) cout<<bs[i][0][1][k]<<endl;
		for(int j=0;j<=n;j++){
			for(int c=0;c<2;c++){
				for(int v=0;v<2;v++){
					int P=p[j][c],H=h[j][c];
					bs[i+1][j][v]|=bs[i][P][v]<<(H*(i+1)+f[j]);
				}
			}
		}
		bs[i+1][n][1]|=bs[i+1][n][0];
	}
	cout<<"Impossible"<<endl;
}
signed main(){
	freopen("string.in" ,"r",stdin );
	freopen("string.out","w",stdout);
	cin>>c>>t;
	while(t--) subt();
	return 0;
}
