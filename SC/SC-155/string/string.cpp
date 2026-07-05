#include<bits/stdc++.h>
using namespace std;
int c,t,n,k,res=9999; char s[220],ss[220],rs[220];
struct data{int px,py,pz,val;}pr[2100][2100][2]; int d1[2100][2100][2];
bool v[2100][2100][2];
int check(int l){ int cnt=0,r=0;
	for(int i=1;i<=l-n+1;i++){ bool flag=1;
		for(int j=1;j<=n;j++) flag&=(s[j]==ss[i+j-1]);
		r|=flag;
	} if(!r) return -1;
	for(int i=1;i<=l;i++) for(int j=i;j<=l;j++){
		if(ss[j]==s[j-i+1]){if(j-i+1==n) break; ++cnt;}
		else if(ss[j]<s[j-i+1]){cnt+=l-j+1; break;}
		else break;
	} return cnt;
}
void dfs(int x){
	if(check(x)==k&&x<res){for(int i=1;i<=x;i++) rs[i]=ss[i]; res=x;}
	if(x<6) ss[x+1]='0',dfs(x+1),ss[x+1]='1',dfs(x+1);
}
int dp1(int i,int j,bool x){ 
	if(j==k&&x) return 0; 
	if(i>2000||j>2000||v[i][j][x]||j>k) return 0x3f3f3f3f;
	if(d1[i][j][x]!=0x3f3f3f3f) return d1[i][j][x];
	int r; v[i][j][x]=1;
	if((r=(dp1(i+1,j+min(n-1,i+1),x||(i+1)>n)+1))<d1[i][j][x])
		d1[i][j][x]=r,pr[i][j][x]={i+1,j+min(n-1,i+1),x||(i+1)>n,0};
	if(i!=0&&(r=dp1(0,j,x)+1)<d1[i][j][x]) d1[i][j][x]=r,pr[i][j][x]={0,j,x,1};
	v[i][j][x]=0; return d1[i][j][x];
}
void print(int i,int j,int x){
	if(j==k&&x) return;
	cout<<pr[i][j][x].val; print(pr[i][j][x].px,pr[i][j][x].py,pr[i][j][x].pz);
}
bool isall0(){for(int i=1;i<=n;i++) if(s[i]=='1') return 0; return 1;}
int main(){
	freopen("string.in","r",stdin),freopen("string.out","w",stdout);
	cin>>c>>t; while(t--){
		cin>>n>>k>>(s+1);
		if(n<=16){
			res=9999; dfs(0); if(res<9999) for(int i=1;i<=res;i++) cout<<rs[i];
			else cout<<"Impossible"; cout<<endl;
		}
		else if(isall0()){ if(n==1){cout<<"Impossible\n";continue;}
			memset(d1,0x3f,sizeof(d1)); int x=dp1(0,0,0);
			if(x>1e9) cout<<"Impossible"; else print(0,0,0); cout<<endl;
		}
	}
}