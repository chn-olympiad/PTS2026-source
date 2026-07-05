#include<bits/stdc++.h>
using namespace std;
const int N=2550;
int c,t;
int n,m;
int cnt;
int a[N],b[N];
string s;
bool check(int len,int x){
    int sum=0,flag=0;
    for(int i=1;i<=len;i++){
        for(int j=i;j<=len;j++){
            if((x&(1<<(j-1)))&&a[j-i+1]==0) break;
            if((x&(1<<(j-1)))==0&&a[j-i+1]==1){
                sum+=len-j+1;
                break;
            }
            if(j-i+1==n){
                flag=1;
                break;
            }
            sum++;
        }
    }
    return (sum==m&&flag);
}
void write(int len,int x){
    if(len<=0){
        cout<<"\n";
        return ;
    }
    cout<<(x&1);
    write(len-1,x/2);
}
bool check1(){
    for(int i=1;i<=n;i++) if(s[i]=='1') return 0;
    return 1;
}
void dfs(int x){
    for(int i=1;;i++){
        if(x<i||i==n){
            a[++cnt]=1;
            dfs(x);
            return ;
        }
        a[++cnt]=0;
        x-=i;
        if(x==0) return ;
    }
}
void solve1(){
    if((n+2)*(n-1)/2>m||n==1){
        cout<<"Impossible\n";
        return ;
    }
    m-=(n+2)*(n-1)/2;
    for(int i=1;i<=n;i++) cout<<a[i];
    int ans=1e9,mim,mii;
    if(m%(n-1)==0){
        for(int i=1;i<=m/(n-1);i++) cout<<0;
        cout<<"\n";
        return ;
    }
    for(int i=0;m>=0;i++){
        cnt=0;
        dfs(m);
        if(cnt+i<ans){
            ans=cnt+i;
            mim=m;
            mii=i;
        }
        m-=n-1;
    }
    for(int i=1;i<=mii;i++) cout<<0;
    cnt=0;
    dfs(mim);
    cout<<1;
    for(int i=1;i<=cnt;i++) cout<<a[i];
    cout<<"\n";
}
bool check2(){
    for(int i=1;i<=n;i++) if(s[i]=='0') return 0;
    return 1;
}
void solve2(){
    if((n+2)*(n-1)/2>m){
        cout<<"Impossible\n";
        return ;
    }
    m-=(n+2)*(n-1)/2;
    for(int i=1;i<=n;i++) cout<<a[i];

}
bool check3(){

}
void solve3(){

}
void solve(){
    cin>>n>>m>>s;
    s=" "+s;
    for(int i=1;i<=n;i++) a[i]=s[i]-'0';
    if(check1()) solve1();
    else if(check2()) solve2();
    else if(check3()) solve3();
    else if(n<=15){
        for(int i=n+1;i<=15;i++){
            for(int j=0;j<(1<<i);j++){
                if(check(i,j)){
                    write(i,j);
                    return ;
                }
            }
        }
        cout<<"Impossible\n";
    }
}
int main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    while(t--) solve();
}
