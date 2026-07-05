#include<bits/stdc++.h>
#define ll long long
using namespace std;
const int maxn=20;

int n,k;
string st;
bool Chk(){
	ll sum=0;
	for(int i=1;i<=n;i++){
		ll cnt=0;
		for(int j=i;j<=n;j++){
			cnt*=2,cnt+=(st[j]=='1');
		}
		sum+=cnt;
		if(sum>=k) return true;
	}
	ll tmp=1;
	for(int i=n;i>=max(1,n-19);i--){
		if(st[i]=='1') sum+=tmp;
		if(sum>=k) return true;
		tmp*=2;
	}
	for(int i=1;i<=n;i++)
		if(n-i+1>20&&st[i]=='1') return true;
	return false;
}

int a[maxn];
bool Cmp(int x,int y){
	for(int i=x,j=1;i<=y&&j<=n;i++,j++){
		if(a[i]>st[j]-'0') return false;
		else if(a[i]<st[j]-'0') return true;
	}
	return y-x+1<n; 
}

bool ChkA(int le){
	bool ye=0;
	for(int i=1;i+n-1<=le;i++){
		bool no=0;
		for(int j=i;j<=i+n-1;j++)
			if(a[j]!=st[j-i+1]-'0'){
				no=1; break;
			}
		if(!no){
			ye=1;
			break;
		}
	}
	if(!ye) return false;
	int cnt=0;
	for(int i=1;i<=le;i++){
		for(int j=i;j<=le;j++){
			if(Cmp(i,j)) cnt++;
		}
	}
	return cnt==k;
}

int b[maxn],dn;
void Dfs(int x){
	if(x-1>=n&&dn>x-1&&ChkA(x-1)){
		dn=x-1;
		for(int i=1;i<x;i++) b[i]=a[i];
	}
	if(x>15) return;
	a[x]=0;
	Dfs(x+1);
	a[x]=1;
	Dfs(x+1);
}

void SolveA(){
	dn=20,Dfs(1);
	if(dn==20){
		printf("Impossible\n");
		return;
	}
	for(int i=1;i<=dn;i++) printf("%d",b[i]);
	printf("\n");
}

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int id,T; cin>>id>>T;
	while(T--){
		cin>>n>>k>>st; st=" "+st;  
		if(n<=15){
			SolveA(); continue;
		}
		if(!Chk()){
			printf("Impossible\n"); continue;
		}
	}
	return 0;
}
