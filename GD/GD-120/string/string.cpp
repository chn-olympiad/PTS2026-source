#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=23;
int C,T,n,k;
char s[N];
void solve(){
	scanf("%d%d%s",&n,&k,s+1);
	int x=0;
	for(int i=1;i<=n;i++) x=x*2+s[i]-'0';
	for(int len=n;len<=15;len++){
		for(int S=0;S<(1<<len);S++){
			bool flag=0;int cnt=0;
			for(int l=0;l<len;l++){
				int v=0;
				for(int r=l;r<len;r++){
					v=v*2+(S>>r&1);
					if(v==x) flag=1;
				}
			}
			for(int l=0;l<len;l++){
				bool fl=0;
				for(int r=l;r<len;r++){
					if(r-l+1>n) break;
					if((S>>r&1)<s[r-l+1]){cnt+=len-r;break;}
					else if((S>>r&1)>s[r-l+1]) break;
					else if(r-l+1!=n) cnt++;
				}
			}
			if(flag && cnt==k){for(int i=len-1;~i;i--) printf("%d",(S>>i&1));puts("");return;}
		}
	}
	puts("Impossible");
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	scanf("%d%d",&C,&T);
	while(T--) solve();
	return 0;
}

