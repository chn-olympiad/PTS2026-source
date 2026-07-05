#include<bits/stdc++.h>
#define For(a,b,c) for(int a=b;a<=c;a++) 
using namespace std;
const int N=210,inf=1e9;
bool Mb_A;
int n,k,c[N],z[N],ans;string s,t;
int check(int len){
	int tot=0,ans=0;
	for(int l=1;l<=len;l++){
		for(int r=l;r<=len;r++){
			if(r-l+1>n||z[r]>c[r-l+1])break;
			if(z[r]==c[r-l+1]){
				if(r-l+1==n)ans=1;
				else tot++;
			}
			else {tot+=len-r+1;break;}
		}
	}
	if(!ans)return -1;
	return tot;
}
void dfs(int len){
	if(len==16)return ;
	z[len]=0;dfs(len+1);
	z[len]=1;dfs(len+1);
	if(len>1){
		if(check(len-1)==k){
			if(!ans||len-1<ans){
				ans=len-1;t="";
				for(int i=1;i<len;i++)t+=char(z[i]+'0');
			}
		}
	}
}
void slove1(){
	ans=0;dfs(0);
	if(ans==0)cout<<"Impossible\n";
	else cout<<t<<"\n";
}
int dp[2200];
void slove2(){
	int tot=n*(n+1)/2-1;
	if(tot>k)cout<<"Impossible\n";
	else{
		k-=tot;ans=inf;
		for(int i=0;;i++){
			int x=k-(n-1)*i;
			if(x<0)break;
			dp[0]=1;for(int j=1;j<=x;j++)dp[j]=inf;
			for(int w=1;w*(w+1)/2<=x&&w<n;w++){
				for(int j=w*(w+1)/2;j<=x;j++)dp[j]=min(dp[j],dp[j-w*(w+1)/2]+w+1);
			}
			if(ans>dp[x]+i){
				ans=dp[x]+i;
				t="";for(int _=1;_<=n+i;_++)t+='0';
				for(int w=1;w*(w+1)/2<=x&&w<=n;w++){
					while(x>=w*(w+1)/2&&dp[x]==dp[x-w*(w+1)/2]+w+1){
						x-=w*(w+1)/2;
						t+='1';for(int _=1;_<=w;_++)t+='0';
					}
				}
			}
		}
		cout<<t<<"\n";
	}
}
int f[2][2100][2100][2];
struct nod{
	int op,x,c;
}pre[2][2100][2100][2];
void slove3(){
	ans=inf;
	For(c,0,1)For(i,0,k)For(x,0,k)For(d,0,1)f[c][i][x][d]=0;
	f[0][0][0][0]=1;
	for(int i=1;i<=k;i++){
		for(int op=0;op<=1;op++){
			for(int x=i;x<=k;x++){
				f[op][i][x][0]|=f[op][i-1][x-i][0]|f[op][i-1][x-i][1];
				if(f[op][i-1][x-i][0])pre[op][i][x][0]={op,x-i,0};
				if(f[op][i-1][x-i][1])pre[op][i][x][0]={op,x-i,1};
			}
			if(i>=n){
				for(int x=n-1;x<=k;x++){
					f[op][i][x][1]|=f[op][i-1][x-(n-1)][1];
					if(f[op][i-1][x-(n-1)][1])pre[op][i][x][1]={op,x-(n-1),1};
				}
				int tot=0;for(int x=i-n+1;x<i;x++)tot+=x;
				for(int x=tot+n-1;x<=k;x++){
					f[1][i][x][1]|=f[op][i-n][x-(n-1)-tot][0];
					if(f[op][i-n][x-(n-1)-tot][0])pre[1][i][x][1]={op,x-(n-1)-tot,-1};
				}
			}
		}
		if(f[1][i][k][0]||f[1][i][k][1]){
			ans=i;
			t="";int op=1,c=0;
			if(f[1][i][k][1])c=1;
			while(i){
				if(pre[op][i][k][c].c==-1){
					for(int _=1;_<=n;_++)t=t+"1";
					int OP=pre[op][i][k][c].op;
					k=pre[op][i][k][c].x;op=OP;i-=n;c=0;
			  	}
				else {
					if(c==0)t=t+"0";else t=t+"1";
					int C=pre[op][i][k][c].c;
					k=pre[op][i][k][c].x;c=C;i--;
				}
			}
			break;
		}
	}
	if(ans==inf)cout<<"Impossible\n";
	else cout<<t<<"\n";
}
bool Mb_B;
int main(){
//	cerr<<fabs(&Mb_B-&Mb_A)/1024/1024<<"\n";
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	
	ios::sync_with_stdio(0);
	cin.tie(0); cout.tie(0);
	
	int ID,T;cin>>ID>>T;
	while(T--){
		cin>>n>>k;
		cin>>s;
		for(int i=1;i<=n;i++)c[i]=s[i-1]-'0';
		if(ID>=1&&ID<=3)slove1();
		if(ID>=4&&ID<=6)slove2();
		if(ID>=7&&ID<=9)slove3();
	}
	return 0;
}
