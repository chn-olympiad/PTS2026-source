#include<bits/stdc++.h>
using namespace std;
inline int rd(){
	int x=0,y=1;char c=getchar();
	for(;c<'0'||c>'9';c=getchar())if(c=='-')y=-1;
	for(;c>='0'&&c<='9';c=getchar())x=(x<<1)+(x<<3)+(c^48);
	return x*y;
}
const int N=205;
int n,t,k;
char s[N],a[N];
bool flg;
void chk(int n){
	int sum=0,ok=0;
	for(int i=1;i<=n;i++){
		int x=0;
		while(i+x<=n&&x+1<=::n&&a[i+x]==s[x+1])x++;
		if(x==::n){
			ok=1;
			sum+=::n-1;
			// cout<<::n-1<<'\n';
		}else{
			if(i+x==n+1)sum+=x;
			else if(s[x+1]=='1')sum+=(n-i+1);
			else sum+=x;
		}
		// cout<<x<<' '<<a[x+i]<<' '<<s[x+1]<<' '<<i+x<<' '<<x+1<<"QWQ"<<'\n';
	}
	if(sum==k&&ok){
		flg=1;
		for(int i=1;i<=n;i++)cout<<a[i];
		cout<<'\n';
	}
}
void dfs(int step,int n){
	if(flg)return ;
	if(step==n+1){
		chk(n);
		return ;
	}
	a[step]='0';dfs(step+1,n);
	a[step]='1';dfs(step+1,n);
}
void sol(){
	n=rd(),k=rd();
	scanf("%s",s+1);
	flg=0;
	for(int i=n;i<=15;i++){
		dfs(1,i);
		if(flg)break;
	}
	if(!flg)cout<<"Impossible\n";
}
signed main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	rd();
	for(t=rd();t--;)sol();
	return 0;
}