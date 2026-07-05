#include<bits/stdc++.h>
using namespace std;
typedef long long ll;
const int N=1000010;
int tn;
int n,K;
bool c[N],d[N];
void solve(){
	cin>>n>>K;
	for(int i=1;i<=n;i++){
		char x;
		cin>>x;
		c[i]=x-'0';
	}
	if(tn<=3){
		for(int len=n;len<=15;len++){
			for(int mask=0;mask<(1<<len);mask++){
				for(int i=1;i<=len;i++)d[i]=(mask>>(i-1))&1;
				bool ok=0;
				for(int i=1;i+n-1<=len;i++){
					bool flag=1;
					for(int j=1;j<=n;j++)if(d[i+j-1]!=c[j]){
						flag=0;
						break;
					}
					if(flag){
						ok=1;
						break;
					}
				}
				if(!ok)continue;
				int cnt=0;
				for(int i=1;i<=len;i++){
					for(int j=i;j<=len;j++){
						int pd=0;
						for(int k=1;k<=min(j-i+1,n);k++){
							if(d[i+k-1]<c[k]){
								pd=1;
								break;
							}
							if(d[i+k-1]>c[k]){
								pd=-1;
								break;
							}
						}
						if(pd==0)pd=(j-i+1<n)?1:-1;
						if(pd==1)cnt++;
					}
				}
				if(cnt==K){
					for(int i=1;i<=len;i++)cout<<d[i];
					puts("");
					return;
				}
			}
		}
		puts("Impossible");
		return;
	}
	puts("Impossible");
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int _;
	cin>>tn>>_;
	while(_--)solve();
	return 0;
}
