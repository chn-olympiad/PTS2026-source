#include<bits/stdc++.h>
using namespace std;
const int maxn = 210;
char a[maxn];
char b[maxn]; 
int n,k;
string ans;
void dfs(int x){
	if(x > ans.size())return;
	for(int i = n;i < x;i++){
		if(string(b+i-n+1,b+i+1) == string(a+1,a+n+1)){
			int cnt = 0;
			for(int i = 1;i < x;i++){
				string s;
				for(int j = i;j < x;j++){
					s += b[j];
					if(s < string(a+1,a+n+1))++cnt;
				}
			}
			if(cnt == k){
				ans = string(b+1,b+x);
				return;
			}
		}
	}
	b[x] = '0';
	dfs(x + 1);
	b[x] = '1';
	dfs(x + 1);
}
int main(){
	freopen("string.in","r",stdin);
	freopen("string.out","w",stdout);
	int c,t;
	scanf("%d%d",&c,&t);
	while(t--){
		scanf("%d%d%s",&n,&k,a+1);
		if(c <= 3){
			ans = string(15,'\0');
			dfs(1);
			puts(ans == string(15,'\0')?"Impossible":ans.c_str());
		}
		else if(c <= 6){
			int v = (n + 2) * (n - 1) >> 1;
			if(k < v){
				puts("Impossible");
				continue;
			}
			k -= v;
			for(int i = 1;i <= n;i++)putchar('0');
			while(k >= (n * (n - 1) >> 1))k -= n - 1,putchar('0');
			string ans,nans;
			while(k >= n - 1){
				int p = k;
				string ans3 = nans;
				while(p){
					ans3 += '1';
					for(int i = 1;i <= p;i++){
						ans3 += '0';
						p -= i;
					}
				}
				if(ans.empty() || ans.size() > ans3.size())ans = ans3;
				nans += '0';
				k -= n - 1;
			}
			if(!k)ans = nans;
			puts(ans.c_str());
		}
		else if(c <= 9){
			int v = (n + 2) * (n - 1) >> 1;
			if(k < v){
				puts("Impossible");
				continue;
			}
			k -= v;
			for(int i = 1;;i++){
				if(k < n + i)break;
				putchar('0');
				k -= n + i;
			}
			for(int i = 1;i <= n;i++){
				putchar('1');
				if(n - i + 1 == k)putchar('0');
			}
			puts("");
		}
	} 
} 
