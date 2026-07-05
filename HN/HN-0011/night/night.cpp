#include<bits/stdc++.h>
using namespace std;
#define MAXN 5005
#define int long long 
const int mod =998244353;
inline int read(){
	int k=0,f=1;char c=getchar();
	while(c<'0'||c>'9'){if(c=='-')f=-1;c=getchar();}
	while(c>='0'&&c<='9'){k=k*10+c-'0';c=getchar();}
	return k*f;
}
inline void write(int x){
	if(x<0)putchar('-');
	if(x<=9){putchar(x+'0');}
	else{write(x/10);putchar(x%10+'0');}
}
int n,m,a[MAXN],b[MAXN];
vector<int>ans;
int T,c;
inline int find(deque<int>aa,int len){
    if(len==m){
        for(int i=1;i<=m;i++)if(aa[i-1]!=b[i]){
			return 0;
		}
        return 1;
    }
    deque<int>bb=aa;
    bb.push_back(aa[0]^aa[1]);
    bb.pop_front();bb.pop_front();
    if(find(bb,len-1)){
        ans.push_back(1);
        return 1;
    }
    bb=aa;
    bb.push_front(aa[len-1]^aa[len-2]);
    bb.pop_back();bb.pop_back();
    if(find(bb,len-1)){
        ans.push_back(2);
        return 1;
    }
    else return 0;
}
inline void solve(){
    n=read();m=read();
    for(int i=1;i<=n;i++){
        a[i]=read();
    }
    for(int i=1;i<=m;i++){
        b[i]=read();
    }
    if(m==1){
        int ans=0;
        for(int i=1;i<=n;i++){
            ans^=a[i];
        }
        if(ans==b[1]){
            printf("Yes\n");
            for(int i=1;i<=n-m;i++){
                write(1);putchar(' ');
            }
            putchar('\n');
        }
        else{
            printf("No\n");
        }
        return;
    }
    deque<int>aa;
    for(int i=1;i<=n;i++){
        aa.push_back(a[i]);
    }
    if(0==find(aa,n))printf("No\n");
    else{
        printf("Yes\n");
        for(int i=ans.size()-1;i>=0;i--){
            write(ans[i]);
            putchar(' ');
        }
        putchar('\n');
        ans.clear();
    }
}
signed main(){
	freopen("night.in","r",stdin);
	freopen("night.out","w",stdout);
    c=read();T=read();
    while(T--){
        solve();
    }
}

