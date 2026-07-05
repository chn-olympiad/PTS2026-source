#include<bits/stdc++.h>
using namespace std;
const int N=210;
int id,t;
int n,k,L,len;
string s;
string now;
int a[N];

bool cmp(int l,int r){
	for(int i=1,j=l;i<=min(r-l+1,n);i++,j++){
		if(now[j]!=s[i-1]){
			if(now[j]<s[i-1]) return true;
			else return false;
		}
	}
	if(r-l+1<n) return true;
	else return false;
}

bool check(){
	now="^";
	for(int i=1;i<=L;i++) now+=(char)('0'+a[i]);
	now+=s;
	for(int i=L+1;i<=len;i++) now+=(char)('0'+a[i]);
	
	int cnt=0;
	for(int l=1;l<=n+len;l++){
		for(int r=l;r<=n+len;r++){
			if(cmp(l,r)) cnt++;
		}
	}
	if(cnt==k) return true;
	else return false;
}

bool dfs(int u){
	if(u>len){
		if(check()) return true;
		return false;
	}
	a[u]=0;
	if(dfs(u+1)) return true;
	a[u]=1;
	if(dfs(u+1)) return true;
	return false;
}

void solve1(){
	scanf("%d%d",&n,&k);
	cin>>s;
	bool ok=0;
	int ed=sqrt(k);
	for(len=1;len<=n&&!ok;len++){
		for(L=0;L<=len&&!ok;L++){
			if(dfs(1)){
				for(int p=1;p<=L;p++) printf("%d",a[p]);
				cout<<s;
				for(int p=L+1;p<=len;p++) printf("%d",a[p]);
				printf("\n");
				ok=1;
				break;
			}
		}
	}
	if(!ok) puts("Impossible");
	return;
}

int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&id,&t);
	while(t--){
		solve1();
	}
	return 0;
}
