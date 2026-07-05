#include<iostream>
#include<cstdio>
constexpr int N = 255;
void quick(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(0);
    std::cout.tie(0);
}
int c;
int a[N],b[N],n,m;
void solve(){
    std::cin>>n>>m;
    for(int i=1;i<=n;++i)std::cin>>a[i];
    for(int i=1;i<=n;++i)std::cin>>b[i];
    if(c==3){
        int res=0;
        for(int i=1;i<=n;++i)res^=a[i];
        if(res==b[1]){
            std::cout<<"Yes\n";
            for(int i=1;i<=n-m;++i)std::cout<<i<<" ";
            std::cout<<"\n";
        }else{
            std::cout<<"No\n";
        }
        return;
    }
}
int main(){
    quick();
    int _;
    std::cin>>_;
    while(_--)solve();
    return 0;
}