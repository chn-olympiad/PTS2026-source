#include<bits/stdc++.h>
using namespace std;
#define int long long
int c,t;
int n,k;
string s;
int qh(int x,int l){
    if(x>=l) return (x+x-l+1)*l/2;
    else return (x+1)*x/2;
}
void solve1(){
    int sum=0;
    for(int i=0;i<n;++i){
        sum=sum*10+s[i]-'0';
    }

}
void solve2(){
    for(int i=1;;++i){
        if(qh(i,n-1)==k){
            for(int j=1;j<=i;++j) cout<<'0';
            cout<<"\n";
            return ;
        }
        if(qh(i,n-1)>k){
            cout<<"Impossible\n";
            return ;
        }
    }
}
void solve3(){
    int l=0;
    for(int i=1;;++i){
        if((i+1)*i/2<k) continue;
        l=i;
        break;
    }
    int sheng=(i+1)*i/2-k;
    for(int i=n-l+1;i>=1;--i)
    return ;

}
void solve4(){
    cout<<"Impossible\n";
    return ;
}
signed main(){
    freopen("string.in","r",stdin);
    freopen("string.out","w",stdout);
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    cin>>c>>t;
    while(t--){
        cin>>n>>k;
        cin>>s;
        int f0=1,f1=1;
        for(int i=0;i<n;++i){
            if(s[i]=='0') f1=0;
            else f0=0;
        }
        if(f0) solve2();
        else if(f1) solve3();
        else if(n<=15) solve1();
        else solve4();
    }
}

