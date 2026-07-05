#include<bits/stdc++.h>
#define int long long
using namespace std;
int read(){
    int x=0,f=1; char ch=getchar();
    while(!isdigit(ch)){
        if(ch=='-') f=-1;
        ch=getchar();
    }
    while(isdigit(ch)){
        x=x*10+ch-'0';
        ch=getchar();
    }
    return x*f;
}

const int N=5005, MOD=998244353;
int n,k;
bool a[N],ans[N],flag;

int compare(int l,int r){
    for(int now1=l,now2=1;now1<=r&&now2<=n;now1++,now2++){
        if(ans[now1]<a[now2]) return -1;
        if(ans[now1]>a[now2]) return 1;
    }
    if(r-l+1 < n) return -1;
    if(r-l+1 == n) return 0;
    return 1;
}

bool check(int len){
    int smaller=0,equal=0;
    for(int l=1;l<=len;l++){
        for(int r=l;r<=len;r++){
            int x=compare(l,r);
            if(x==-1) smaller++;
            if(x==0) equal++;
        }
    }
    if(equal>=1&&smaller==k) return 1;
    return 0;
}

void dfs(int x,int l){
    if(x>l){
        if(check(l)) flag=1;
        return;
    }
    if(flag) return;
    ans[x]=0; dfs(x+1,l);
    if(flag) return;
    ans[x]=1; dfs(x+1,l);
}

signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    int C=read(),T=read();
    while(T--){
        flag=0;
        n=read(), k=read();
        for(int i=1;i<=n;i++) a[i]=(getchar()=='1');
        for(int l=n;l<=15;l++){
            dfs(1,l);
            if(flag){
                for(int i=1;i<=l;i++) cout<<(int)ans[i];
                cout<<"\n";
                break;
            }
        }
        if(flag) continue;
        cout<<"Impossible\n";
    }
}