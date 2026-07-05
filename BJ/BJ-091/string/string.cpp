#include <bits/stdc++.h>
using namespace std;
const int N=55,K=2005,INF=1e9;
int n,k,dp[N][K][2],f[N][K][103][2],up=20;
string s;
struct Node{int len,typ;}lstL[N][K][2];
struct Nodef{int len,typ,c0;}lstLf[N][K][103][2];
inline bool check(int sta,int len) {
	bool hav=0; int cnt=0; string now,sub;
	for (int i=0;i<len;i++) now[i]=char(((sta>>i)&1)+'0');
	for (int i=0;i<len;i++) {
		for (int j=i;j<len;j++) {
			sub.clear();
			for (int k=i;k<=j;k++) sub+=now[k];
			if (sub<s) cnt++;
			if (sub==s) hav=1;
		}
	}
	return hav&&cnt==k;
}
inline int calc(int len) {
	if (len<=n-1) return (len+1)*len/2;
	return (len-(n-1))*(n-1)+(n-1)*n/2;
}
inline void output(int i,int j,int typ) {
	if (i==1) {
		for (int l=1;l<=lstL[i][j][typ].len;l++) cout<<'0';
		return ;
	}
	output(i-1,j-calc(lstL[i][j][typ].len),lstL[i][j][typ].typ);
	cout<<'1'; for (int l=1;l<=lstL[i][j][typ].len;l++) cout<<'0';
}
inline void output2(int i,int j,int c0,int typ,int flg) {
	if (!i) return ;
	if (((i&1)^flg)) {//1
		int now=calc(lstLf[i][j][c0][typ].len)+lstLf[i][j][c0][typ].c0*lstLf[i][j][c0][typ].len;
		output2(i-1,j-now,lstLf[i][j][c0][typ].c0,lstLf[i][j][c0][typ].typ,flg);
	}
	else {
		int now=(lstLf[i][j][c0][typ].len+1)*lstLf[i][j][c0][typ].len/2+lstLf[i][j][c0][typ].c0*lstLf[i][j][c0][typ].len;
		output2(i-1,j-now,lstLf[i][j][c0][typ].c0,lstLf[i][j][c0][typ].typ,flg);
	}
	for (int l=1;l<=lstLf[i][j][c0][typ].len;l++) cout<<((i&1)^flg);
}
inline bool work1() {
	for (int i=0;i<=up;i++)
		for (int j=0;j<=k;j++)
			for (int c0=0;c0<=100;c0++) f[i][j][c0][0]=f[i][j][c0][1]=INF,lstLf[i][j][c0][0]=lstLf[i][j][c0][1]={0,0,0};
	f[0][0][0][0]=0; int now;
	for (int i=1;i<=up;i++) {
		for (int j=0;j<=k;j++) {
			for (int c0=0;c0<=100;c0++) {
				for (int l=1;l<=100;l++) {
					if (i&1) { // 0
						now=(l+1)*l/2+c0*l;
						if (j+now>k||c0+l>100) break;
						if (f[i-1][j][c0][1]+l<f[i][j+now][c0+l][1]) f[i][j+now][c0+l][1]=f[i-1][j][c0][1]+l,lstLf[i][j+now][c0+l][1]={l,1,c0};
						if (f[i-1][j][c0][0]+l<f[i][j+now][c0+l][0]) f[i][j+now][c0+l][0]=f[i-1][j][c0][0]+l,lstLf[i][j+now][c0+l][0]={l,0,c0};
					}
					else { // 1
						now=calc(l)+c0*l;
						if (j+now>k||c0+min(n-1,l)>100) break;
						if (f[i-1][j][c0][1]+l<f[i][j+now][c0+min(n-1,l)][1]) f[i][j+now][c0+min(n-1,l)][1]=f[i-1][j][c0][1]+l,lstLf[i][j+now][c0+min(n-1,l)][1]={l,1,c0};
						if (l>=n) {if (f[i-1][j][c0][0]+l<f[i][j+now][c0+min(n-1,l)][1]) f[i][j+now][c0+min(n-1,l)][1]=f[i-1][j][c0][0]+l,lstLf[i][j+now][c0+min(n-1,l)][1]={l,0,c0};}
						else {if (f[i-1][j][c0][0]+l<f[i][j+now][c0+min(n-1,l)][0]) f[i][j+now][c0+min(n-1,l)][0]=f[i-1][j][c0][0]+l,lstLf[i][j+now][c0+min(n-1,l)][0]={l,0,c0};}
					}
				}
			}
		}
	}
	int res=INF,tot,c;
	for (int i=1;i<=up;i++)
		for (int c0=0;c0<=100;c0++) 
			if (f[i][k][c0][1]<res) res=f[i][k][c0][1],tot=i,c=c0;
	if (res==INF) return 0;
	output2(tot,k,c,1,1); cout<<"\n";
	return 1;
}
inline void work2() {
	for (int i=0;i<=up;i++)
		for (int j=0;j<=k;j++)
			for (int c0=0;c0<=100;c0++) f[i][j][c0][0]=f[i][j][c0][1]=INF,lstLf[i][j][c0][0]=lstLf[i][j][c0][1]={0,0,0};
	f[0][0][0][0]=0; int now;
	for (int i=1;i<=up;i++) {
		for (int j=0;j<=k;j++) {
			for (int c0=0;c0<=100;c0++) {
				for (int l=1;l<=100;l++) {
					if (!(i&1)) { // 0
						now=(l+1)*l/2+c0*l;
						if (j+now>k||c0+l>100) break;
						if (f[i-1][j][c0][1]+l<f[i][j+now][c0+l][1]) f[i][j+now][c0+l][1]=f[i-1][j][c0][1]+l,lstLf[i][j+now][c0+l][1]={l,1,c0};
						if (f[i-1][j][c0][0]+l<f[i][j+now][c0+l][0]) f[i][j+now][c0+l][0]=f[i-1][j][c0][0]+l,lstLf[i][j+now][c0+l][0]={l,0,c0};
					}
					else { // 1
						now=calc(l)+c0*l;
						if (j+now>k||c0+min(n-1,l)>100) break;
						if (f[i-1][j][c0][1]+l<f[i][j+now][c0+min(n-1,l)][1]) f[i][j+now][c0+min(n-1,l)][1]=f[i-1][j][c0][1]+l,lstLf[i][j+now][c0+min(n-1,l)][1]={l,1,c0};
						if (l>=n) {if (f[i-1][j][c0][0]+l<f[i][j+now][c0+min(n-1,l)][1]) f[i][j+now][c0+min(n-1,l)][1]=f[i-1][j][c0][0]+l,lstLf[i][j+now][c0+min(n-1,l)][1]={l,0,c0};}
						else {if (f[i-1][j][c0][0]+l<f[i][j+now][c0+min(n-1,l)][0]) f[i][j+now][c0+min(n-1,l)][0]=f[i-1][j][c0][0]+l,lstLf[i][j+now][c0+min(n-1,l)][0]={l,0,c0};}
					}
				}
			}
		}
	}
	int res=INF,tot,c;
	for (int i=1;i<=up;i++)
		for (int c0=0;c0<=100;c0++) 
			if (f[i][k][c0][1]<res) res=f[i][k][c0][1],tot=i,c=c0;
	if (res!=INF) output2(tot,k,c,1,0),cout<<"\n";
	else cout<<"Impossible\n";
}
int main() {
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	ios::sync_with_stdio(0);cin.tie(0);cout.tie(0);
	int id,T; cin>>id>>T;
	while (T--) {
		cin>>n>>k>>s;
		if (id<=3) {
			bool flg=0;
			for (int i=n;i<=15;i++) {
				int mx=(1<<i)-1,res=-1;
				for (int sta=0;sta<=mx;sta++)
					if (check(sta,i)) {res=sta;break;}
				if (res!=-1) {
					for (int j=0;j<i;j++) cout<<((res>>j)&1);
					cout<<"\n"; flg=1; break;
				}
			}
			if (!flg) cout<<"Impossible\n";
		}
		else if (id<=6) {
			if (n==1) {cout<<"Impossible\n"; continue;}
			for (int i=0;i<=up;i++)
				for (int j=0;j<=k;j++) dp[i][j][0]=dp[i][j][1]=INF,lstL[i][j][0]=lstL[i][j][1]={0,0};
			dp[0][0][0]=0; int now;
			for (int i=1;i<=up;i++) {
				for (int j=0;j<=k;j++) {
					for (int l=1;l<=2000;l++) {
						now=calc(l); if (j+now>k) break;
						if (dp[i-1][j][1]+l+1<dp[i][j+now][1]) dp[i][j+now][1]=dp[i-1][j][1]+l+1,lstL[i][j+now][1]={l,1};
						if (l>=n) {if (dp[i-1][j][0]+l+1<dp[i][j+now][1]) dp[i][j+now][1]=dp[i-1][j][0]+l+1,lstL[i][j+now][1]={l,0};}
						else {if (dp[i-1][j][0]+l+1<dp[i][j+now][0]) dp[i][j+now][0]=dp[i-1][j][1]+l+1,lstL[i][j+now][0]={l,0};}
					}
				}
			}
			int tot,len=INF;
			for (int i=1;i<=up;i++)
				if (dp[i][k][1]<len) len=dp[i][k][1],tot=i;
			if (len!=INF) output(tot,k,1),cout<<"\n";
			else cout<<"Impossible\n";
		}
		else if (id<=9) {
			//01010101...
			if (work1()) continue;
			//10101010...
			work2();
		}
	}
	return 0;
}