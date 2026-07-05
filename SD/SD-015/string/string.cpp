#include<bits/stdc++.h>
#define INF 0x3f3f3f3f
using namespace std;
template<typename T> void read(T &x){
	x=0;int f=0;char c=getchar();
	for(;c<'0'||c>'9';c=getchar()) f=(c=='-');
	for(;c>='0'&&c<='9';c=getchar()) x=x*10+c-'0';
	if(f) x=-x;
}
int ty,T,n,k;
char s[205];

int M=98564000; 
int dp[100000000],pre[100000000];
int num(int k,int st,int cnt,int flag){
	return ((k*205+st)*80+cnt)*2+flag;
}
int trans[205][2],addcnt[205][2],addk[205][2];
int nxt[205];

void solve(){
	for(int i=2,j=0;i<=n;i++){
		while(j&&s[j+1]!=s[i]) j=nxt[j];
		if(s[j+1]==s[i]) nxt[i]=++j;
		else nxt[i]=0; 
	}
	for(int i=0;i<=n;i++){
		for(int c=0;c<2;c++){
			trans[i][c]=addcnt[i][c]=addk[i][c]=0;
			for(int j=i;j>=0;j=nxt[j]){
				if(j==n) continue;
				if(s[j+1]-'0'==c) {
					trans[i][c]=max(trans[i][c],j+1);
					if(j+1!=n) addk[i][c]++;
				}else if(c<s[j+1]-'0'){
					addk[i][c]++;
					addcnt[i][c]++;
				}
				if(j==0) break;
			}
		}
	}
	memset(dp,0x3f,sizeof(dp));
	dp[num(0,0,0,0)]=0;
	int p=-1;
	for(int i=0;i<=k;i++){
		for(int j=0;j<=n;j++){
			for(int l=0;l<80;l++){
				for(int flag=0;flag<2;flag++){
					int num1=num(i,j,l,flag);
					if(dp[num1]==INF) continue;
					if(i==k&&flag==1&&(p==-1||dp[num1]<dp[p])) p=num1;
					for(int c=0;c<2;c++){
						int num2=num(i+addk[j][c]+l,trans[j][c],l+addcnt[j][c],flag|(trans[j][c]==n));
						if(i+addk[j][c]+l<=k&&dp[num2]>dp[num1]+1){
							dp[num2]=dp[num1]+1;
							pre[num2]=num1+c*M;
						}
					}
				} 
			}
		}
		int j=0;
		for(int l=0;l<80;l++){
			for(int flag=0;flag<2;flag++){
				int num1=num(i,j,l,flag);
				if(dp[num1]==INF) continue;
				if(i==k&&flag==1&&(p==-1||dp[num1]<dp[p])) p=num1;
				for(int c=0;c<2;c++){
					int num2=num(i+addk[j][c]+l,trans[j][c],l+addcnt[j][c],flag|(trans[j][c]==n));
					if(i+addk[j][c]+l<=k&&dp[num2]>dp[num1]+1){
						dp[num2]=dp[num1]+1;
						pre[num2]=num1+c*M;
					}
				}
			} 
		}
	}
	if(p==-1){
		puts("Impossible");
		return;
	}
	string ans="";
	while(p){
		p=pre[p];
		if(p>=M) ans='1'+ans,p-=M;
		else ans='0'+ans;
	}
	cout<<ans<<"\n";
}


int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	read(ty),read(T);
	while(T--){
		read(n),read(k);
		scanf("%s",s+1);
		solve();
	}
	return 0;
}
