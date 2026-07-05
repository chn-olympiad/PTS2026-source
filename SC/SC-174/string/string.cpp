#include<bits/stdc++.h>
using namespace std;
const int maxn=200+10;
const int inf=1e9;
int tid,T,n,k,ans,a[maxn],pans[maxn];
string s;
bool check(int len){
	int ok1=0;
	for(int i=1;i<=len;i++){
		if(i+n-1>len) break;
		int ok2=1;
		for(int j=1;j<=n;j++){
			char c=s[j-1];
			if(a[i+j-1]!=c-'0'){
				ok2=0;
				break;
			}
		}
		if(ok2){
			ok1=1;
			break;
		}
	}
	if(!ok1) return false;
	int cnt=0;
	for(int i=1;i<=len;i++){
		string t="";
		for(int j=i;j<=len;j++){
			t+=(a[j]+'0');
			if(t<s) cnt++;
			else break;
		}
		if(cnt>k) break;
	}
	if(cnt!=k) return false;
	if(len<ans) ans=len;
	for(int i=1;i<=ans;i++) pans[i]=a[i];
	return true;
}
void dfs(int x){
	if(x-1>=ans) return ;
	if(check(x-1)) return ;
	if(x>15) return ;
	a[x]=0;
	dfs(x+1);
	a[x]=1;
	dfs(x+1);
	return ;
}
int main()
{
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	cin>>tid>>T;
	while(T--){
		scanf("%d%d",&n,&k); cin>>s;
		ans=inf; dfs(1);
		if(ans==inf) printf("Impossible\n");
		else {
			for(int i=1;i<=ans;i++) printf("%d",pans[i]);
			printf("\n");
		}
	}
	return 0;
}